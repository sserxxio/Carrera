package org.example.practica6;

import jade.core.Agent;
import jade.core.AID;
import jade.core.behaviours.CyclicBehaviour;
import jade.core.behaviours.TickerBehaviour;
import jade.domain.DFService;
import jade.domain.FIPAAgentManagement.*;
import jade.content.lang.sl.SLCodec;
import jade.domain.FIPANames;
import jade.lang.acl.ACLMessage;
import javafx.application.Platform;
import org.example.practica6.ontologia.*;

import java.util.*;

public class AgenteVender extends Agent {

    private Libro libro;
    private int precioActual;
    private int incremento;
    private AVController controlador;
    private ComportamientoVender comportamiento;

    private Set<AID> compradoresActivos = new HashSet<>();
    private AID ultimoPostor = null;

    @Override
    protected void setup() {

        //Activamos la comunicacion objeto-agente para poder eliminarlo desde la ventana
        setEnabledO2ACommunication(true, 0);

        //Cogemos los argumentos del agente
        Object[] args = getArguments();
        if (args == null || args.length < 4) {
            controlador.log("Argumentos insuficientes. Cerrando vendedor.");
            doDelete();
            return;
        }

        String titulo = (String) args[0];
        precioActual = (int) args[1];
        incremento = (int) args[2];
        controlador = (AVController) args[3];

        libro = new Libro();
        libro.setTitulo(titulo);

        controlador.log(getLocalName() + " vende '" + titulo + "' desde " + precioActual + "€ (+" + incremento + ")");

        //Registramos el lenguaje y la ontologia
        getContentManager().registerLanguage(new SLCodec());
        getContentManager().registerOntology(OntologiaSubasta.getInstance());

        //Registramos al agente en las paginas amarillas
        try {
            DFAgentDescription dfd = new DFAgentDescription();
            dfd.setName(getAID());

            ServiceDescription sd = new ServiceDescription();
            sd.setType("vendedor-subasta");
            sd.setName("vendedor-libros");

            dfd.addServices(sd);
            DFService.register(this, dfd);

        } catch (Exception e) {
            e.printStackTrace();
        }

        comportamiento = new ComportamientoVender(this, 10000);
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

    private class ComportamientoVender extends TickerBehaviour {

        public ComportamientoVender(Agent a, long period) {
            super(a, period);
        }

        @Override
        protected void onTick() {

            //Buscamos compradores
            try {
                DFAgentDescription template = new DFAgentDescription();
                ServiceDescription sd = new ServiceDescription();
                sd.setType("comprador-subasta");
                template.addServices(sd);

                DFAgentDescription[] result = DFService.search(myAgent, template);

                compradoresActivos.clear();
                for (DFAgentDescription dfd : result) {
                    compradoresActivos.add(dfd.getName());
                }

            } catch (Exception e) {
                e.printStackTrace();
            }

            //Si no hay compradores para el libro, acabamos la subasta, aunque comenzara de vuelta en 10 segundos
            if (compradoresActivos.isEmpty()) {
                controlador.log("Subasta vacia para '" + libro.getTitulo() + "'");
                return;
            }

            //Recibimos las respuestas del anterior mensaje
            ACLMessage msg;
            Set<AID> retirados = new HashSet<>();

            Set<AID> compradoresDispuestos = new HashSet<>();

            while ((msg = receive()) != null) {

                if (msg.getPerformative() == ACLMessage.PROPOSE) {
                    ultimoPostor = msg.getSender();
                    compradoresDispuestos.add(ultimoPostor);
                }
                if (msg.getPerformative() == ACLMessage.REFUSE) {
                    retirados.add(msg.getSender());
                }
            }
            compradoresActivos.removeAll(retirados);

            //Si solo queda un comprador, se le adjudica el libro, si no queda ninguno, se le da el ultimo que pujo
            if (compradoresDispuestos.size() == 1) {
                ultimoPostor = compradoresDispuestos.iterator().next();
                finalizarSubasta();
                stop();
                return;
            }
            if (compradoresDispuestos.isEmpty()) {
                finalizarSubasta();
                stop();
                return;
            }

            //Enviamos el mensaje si hay compradores
            ACLMessage cfp = new ACLMessage(ACLMessage.CFP);
            compradoresActivos.forEach(cfp::addReceiver);

            cfp.setLanguage(FIPANames.ContentLanguage.FIPA_SL);
            cfp.setOntology(OntologiaSubasta.getInstance().getName());

            PrecioActual pa = new PrecioActual();
            pa.setLibro(libro);
            pa.setPrecio(precioActual);

            try {
                getContentManager().fillContent(cfp, pa);
                send(cfp);
                controlador.log(getLocalName() + " lanza precio: " + precioActual + "€");
            } catch (Exception e) {
                e.printStackTrace();
            }

            precioActual += incremento;
        }

        private void finalizarSubasta() {

            if (ultimoPostor != null) {
                precioActual -= incremento;
                controlador.log("Libro '" + libro.getTitulo() + "' adjudicado a " + ultimoPostor.getLocalName()
                        + " por " + precioActual + "€");

                enviarAdjudicacion(ultimoPostor);
                salirDeSubasta();
            } else {
                controlador.log("Subasta vacia para '" + libro.getTitulo() + "'");
            }
        }

        private void enviarAdjudicacion(AID ganador) {

            //Creamos un mensaje de tipo INFORM para anunciar al ganador que consiguio el libro
            ACLMessage msg = new ACLMessage(ACLMessage.INFORM);
            msg.addReceiver(ganador);

            msg.setLanguage(FIPANames.ContentLanguage.FIPA_SL);
            msg.setOntology(OntologiaSubasta.getInstance().getName());

            Adjudicar adj = new Adjudicar();
            adj.setLibro(libro);
            adj.setPrecioFinal(precioActual);

            try {
                getContentManager().fillContent(msg, adj);
                send(msg);
            } catch (Exception e) {
                e.printStackTrace();
            }
        }
    }
}
