package org.example.practica6;

import jade.core.AID;
import jade.core.Agent;
import jade.core.behaviours.CyclicBehaviour;
import jade.domain.DFService;
import jade.domain.FIPAAgentManagement.*;
import jade.content.ContentElement;
import jade.content.lang.sl.SLCodec;
import jade.domain.FIPANames;
import jade.lang.acl.ACLMessage;
import javafx.application.Platform;
import org.example.practica6.ontologia.*;

import java.util.ArrayList;

public class AgenteComprar extends Agent {

    private String tituloLibro;
    private int precioMaximo;
    private ACController controlador;
    private ComportamientoComprar comportamiento;

    @Override
    protected void setup() {

        //Activamos la comunicacion objeto-agente para poder eliminarlo desde la ventana
        setEnabledO2ACommunication(true, 0);

        //Cogemos los argumentos del agente
        Object[] args = getArguments();
        if (args == null || args.length < 3) {
            controlador.log("Argumentos insuficientes. Cerrando comprador.");
            doDelete();
            return;
        }
        tituloLibro = (String) args[0];
        precioMaximo = (int) args[1];
        controlador = (ACController) args[2];

        Platform.runLater(() ->{
            controlador.log(getLocalName() + " buscando '" + tituloLibro + "' con precio máximo " + precioMaximo + "€...");
        });

        //Registramos el lenguaje y la ontologia
        getContentManager().registerLanguage(new SLCodec());
        getContentManager().registerOntology(OntologiaSubasta.getInstance());

        //Registramos al agente en las paginas amarillas
        try {
            DFAgentDescription dfd = new DFAgentDescription();
            dfd.setName(getAID());

            ServiceDescription sd = new ServiceDescription();
            sd.setType("comprador-subasta");
            sd.setName("comprador-libros");

            dfd.addServices(sd);
            DFService.register(this, dfd);

        } catch (Exception e) {
            e.printStackTrace();
        }

        comportamiento = new ComportamientoComprar();
        addBehaviour(comportamiento);

        //Añadimos el comportamiento de cierre
        addBehaviour(new CyclicBehaviour() {
            @Override
            public void action() {
                Object cmd = getO2AObject();
                if (cmd == null) {
                    block();
                    return;
                }

                if (cmd instanceof SalirSubastaComando) {
                    controlador.log(getLocalName() + " recibe orden SALIR");
                    salirDeSubasta();
                }
            }
        });
    }

    public void salirDeSubasta() {

        //Nos retiramos de la subasta actual y eliminamos el comportamiento
        if (comportamiento != null && comportamiento.estaActiva()) {
            comportamiento.enviarRetraerse();
        }
        if (comportamiento != null) {
            removeBehaviour(comportamiento);
            comportamiento = null;
        }

        //Borrams al agente del registro y lo eliminamos
        try {
            DFService.deregister(this);
        } catch (Exception e) {
            e.printStackTrace();
        }

        //Mandamos un ultimo mensaje para asegurarnos de que no queda ninguno antes de que se cierre
        Platform.runLater(() -> controlador.log("Agente finalizado"));
        doDelete();
    }

    private class ComportamientoComprar extends CyclicBehaviour {

        private boolean activa = true;
        private AID ultimoVendedor;
        private Libro libroInteres;
        private ArrayList<AID> listaNegra = new ArrayList<>();

        public boolean estaActiva() {
            return activa;
        }

        public void enviarRetraerse() {

            if (ultimoVendedor == null || libroInteres == null) {
                activa = false;
                return;
            }

            try {
                ACLMessage msg = new ACLMessage(ACLMessage.REFUSE);
                msg.addReceiver(ultimoVendedor); // Guardar referencia al vendedor activo
                Retraerse r = new Retraerse();
                r.setLibro(libroInteres); // libro actual

                msg.setLanguage(FIPANames.ContentLanguage.FIPA_SL);
                msg.setOntology(OntologiaSubasta.getInstance().getName());

                getContentManager().fillContent(msg, r);
                send(msg);

            } catch (Exception e) {
                e.printStackTrace();
            }
            activa = false;
        }

        @Override
        public void action() {

            //Intentar recibir un mensaje, si no hay mensaje duerme
            ACLMessage msg = receive();
            if (msg == null) {
                block();
                return;
            }

            //El mensaje de tipo INFORM nos indica si ganamos
            if (msg.getPerformative() == ACLMessage.INFORM) {
                try {
                    ContentElement ce = getContentManager().extractContent(msg);

                    if (ce instanceof Adjudicar) {
                        Adjudicar adj = (Adjudicar) ce;
                        controlador.log(getLocalName() + " ganaste la subasta de '" + adj.getLibro().getTitulo() + "' por "
                                + adj.getPrecioFinal() + "€");
                        activa = false;
                        salirDeSubasta();
                    }

                } catch (Exception e) {
                    e.printStackTrace();
                }
            }

            //Los mensajes de tipo cfp son para recibir el precio del libro en cada momento
            if (msg.getPerformative() == ACLMessage.CFP) {

                //Comprobamos si ya nos hemos retraido de esa subasta
                if(listaNegra.contains(msg.getSender())){
                    block();
                    return;
                }
                try {
                    //Extraemos el contenido del mensaje y lo pasamos a clase de Java
                    ContentElement ce = getContentManager().extractContent(msg);

                    if (ce instanceof PrecioActual) {
                        PrecioActual pa = (PrecioActual) ce;

                        //Comprobamos si es el libro que nos interesa
                        if (!pa.getLibro().getTitulo().equalsIgnoreCase(tituloLibro)) {
                            return;
                        }

                        //Guardamos datos para poder retirarnos
                        this.ultimoVendedor = msg.getSender();
                        this.libroInteres = pa.getLibro();

                        int precio = pa.getPrecio();

                        controlador.log("Precio recibido: " + precio);

                        //Creamos el mensaje de respuesta
                        ACLMessage reply = msg.createReply();

                        //Si podemos pagarlo, mandamos un mensaje de PROPOSE de tipo Pujar
                        if (precio <= precioMaximo) {
                            reply.setPerformative(ACLMessage.PROPOSE);

                            Pujar puja = new Pujar();
                            puja.setLibro(pa.getLibro());
                            puja.setPrecio(precio);

                            getContentManager().fillContent(reply, puja);

                            Platform.runLater(() ->{
                                controlador.log("Precio aceptado, PUJA");
                            });

                        } else {
                            //Si no nos da el dinero, madamos mensaje REFUSE y guardamos al vendedor enuna lista negra para no leer mas mensajes suyos
                            reply.setPerformative(ACLMessage.REFUSE);

                            Retraerse r = new Retraerse();
                            r.setLibro(pa.getLibro());
                            getContentManager().fillContent(reply, r);

                            listaNegra.add(ultimoVendedor);

                            Platform.runLater(() ->{
                                controlador.log("Precio rechazado, RETRAERSE");
                            });
                        }

                        //Mandamos la respuesta
                        send(reply);
                    }

                } catch (Exception e) {
                    e.printStackTrace();
                }
            }
        }
    }
}
