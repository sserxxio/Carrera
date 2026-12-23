package org.example.practica5b;

import java.io.*;
import java.rmi.RemoteException;
import java.rmi.server.UnicastRemoteObject;
import java.util.*;

public class ServerImpl extends UnicastRemoteObject implements ServerInt {

    private Map<String, Double> valores;
    private ArrayList<Alerta> alertas;
    private HashMap<String, ClientInt> clientes;

    private static String arquivoUsuarios = "usuarios.txt";

	public ServerImpl() throws RemoteException {
        super( );
        clientes = new HashMap<>();
        alertas = new ArrayList<>();
    }

    //Una vez conseguimos los valores en el Scraper, los actualizamos
    public void setValores(Map<String, Double> newValores) throws Exception {
        valores = newValores;

        //Si hay clientes, les actualizamos los valores
        if(!clientes.isEmpty()){
            Set<String> nombres = clientes.keySet();
            for(String nombre : nombres){
                ClientInt client = clientes.get(nombre);
                client.setValores(valores);
            }

            //Si alguna alerta tiene que activarse, se notifica
            for(Alerta alerta : alertas){
                double valorAct = valores.get(alerta.empresa);

                if(valorAct > alerta.valor && !alerta.compra || valorAct < alerta.valor && alerta.compra){
                    ClientInt cliente = clientes.get(alerta.user);
                    cliente.crearAlerta(alerta);
                }
            }
        }
    }


    public Map<String, Double> novoUsuario(ClientInt clienteNuevo) throws RemoteException{

        String nome = clienteNuevo.getNombre();
        try{
            //Si el usuario existe no creamos uno nuevo
            if(!usuarioExiste(nome))
            {
                //Escribimos el nuevo usuario en el archivo
                FileWriter f = new FileWriter(arquivoUsuarios, true);
                try(BufferedWriter w = new BufferedWriter(f)){
                    w.write(nome + "|");
                    w.newLine();
                }
                System.out.println("Usuario " + nome + " rexistrado");
            }
            clientes.put(nome, clienteNuevo);
        }catch(Exception e){
            System.out.println("Erro en novo usuario: " + e);
        }

        //Leemos las alertas del usuario y las guardamos, luego le mandamos sus notificaciones
        System.out.println("Usuario " + nome + " conectado.");

        ArrayList<Alerta> alertasUser = leerAlertas(nome);
        alertas.addAll(alertasUser);

        mandarNotificaciones(clienteNuevo);
        return valores;
    }

    //Se recogen las notifiaciones del usuario y se le mandan
    public void mandarNotificaciones(ClientInt cliente) throws RemoteException {
        String nombre = cliente.getNombre();
        ArrayList<Alerta> alertasUser = leerAlertas(nombre);
        cliente.setAlertas(alertasUser);
    }

    public void borrarCliente(ClientInt cliente) throws RemoteException {

        //Quitamos al cliente de la lista
        clientes.remove(cliente);

        //Usamos un iterador para borrar las alertas del usuario sin dar error
        Iterator<Alerta> it = alertas.iterator();
        while (it.hasNext()) {
            var alerta = it.next();
            if (alerta.user.equals(cliente.getNombre())) {
                it.remove();
            }
        }

        System.out.println("Usuario " + cliente.getNombre() + " desconectado");

    }

    //Función para comprobar si el nombre de un usuario dado ya está registrado en el archivo
    private boolean usuarioExiste(String nome) throws Exception{

        //Si no existe el archivo, devolvemos false
        String cadea;
        File arq = new File(arquivoUsuarios);
        if(!arq.exists()) return false;

        //Leemos el archivo linea a linea hasta encontrar al usuario
        FileReader f = new FileReader(arquivoUsuarios);
        BufferedReader b = new BufferedReader(f);
        while((cadea = b.readLine())!=null){
            if(cadea.startsWith(nome+":")) return true;
        }
        return false;
    }

    public ArrayList<Alerta> leerAlertas(String nome) throws java.rmi.RemoteException{
        ArrayList<Alerta> alertasUser = new ArrayList<>();

        //Leemos el archivo y guardamos las alertas del usuario
        try(FileReader f = new FileReader(arquivoUsuarios)){
            BufferedReader b = new BufferedReader(f);
            String cadea;
            //Separamos la cadena leida en partes
            while((cadea = b.readLine())!=null){
                String[] partes = cadea.split("\\|");

                //Comprobamos que el nombre leido coincida con el proporcionado
                if(partes[0].equals(nome)){
                    for(var alertaInd : partes){
                        if(alertaInd.equals(partes[0])){
                            continue;
                        }
                        String[] partesAlerta = alertaInd.split("\\:");
                        Alerta nuevaAlerta = new Alerta(nome, partesAlerta[0], Double.parseDouble(partesAlerta[1]), Boolean.parseBoolean(partesAlerta[2]));
                        alertasUser.add(nuevaAlerta);
                    }
                    break;
                }
            }
        }catch(Exception e){
            System.out.println("Error encontrando alertas: " + e);
        }
        return alertasUser;
    }

    public void nuevaAlerta(Alerta newAlerta, boolean anadir){

        try{
            //Reescribimos las alertas en el archivo
            reescribirAlertas(newAlerta,anadir);

            //Actualizamos las alertas al cliente
            String nombre = newAlerta.user;
            ClientInt cliente = clientes.get(nombre);

            ArrayList<Alerta> alertasUser = leerAlertas(nombre);
            cliente.setAlertas(alertasUser);
        } catch (RemoteException e) {
            System.out.println("Error reescribiendo alerta: ");
            throw new RuntimeException(e);
        }
    }

    //Reescribir la lista de alertas de un usuario
    public void reescribirAlertas(Alerta nuevaAlerta, boolean anadir) throws RemoteException{
        try {

            //Quitamos o añadimos la alerta de la lista
            if(anadir){
                alertas.add(nuevaAlerta);
            }else{
                alertas.remove(nuevaAlerta);
            }

            String nome = nuevaAlerta.user;
            ArrayList<String> alertasUsuario = new ArrayList<>();
            ArrayList<String> arqEntero = new ArrayList<>();

            //Pasamos la alerta a un formato de texto
            String alertaTexto = new String(nuevaAlerta.empresa +":"+  nuevaAlerta.valor +":"+ nuevaAlerta.compra);

            //Leemos el archivo de usuarios
            FileReader r = new FileReader(arquivoUsuarios);
            BufferedReader b = new BufferedReader(r);
            String cadea;

            while((cadea = b.readLine())!=null) {
                String[] partes = cadea.split("\\|");

                //Comprobamos si el nombre encontrado coindice con el del usuario a modificar
                //Añadimos o borramos la alerta, segun lo que haga falta
                if (partes[0].equals(nome)) {

                    if(partes.length == 1){
                        alertasUsuario.add(alertaTexto);
                    }else{
                        alertasUsuario.addAll(Arrays.asList(partes));
                        alertasUsuario.remove(partes[0]);

                        if (anadir && !alertasUsuario.contains(alertaTexto)){
                            alertasUsuario.add(alertaTexto);  //Añadimos la alerta
                        }
                        else if(!anadir){
                            alertasUsuario.remove(alertaTexto); //Quitamos la alerta
                        }
                    }

                    //Creamos la nueva linea
                    StringBuilder nuevaLinea = new StringBuilder();
                    nuevaLinea.append(nome + "|");
                    for(var alertaS : alertasUsuario){
                        nuevaLinea.append(alertaS + "|");
                    }
                    arqEntero.add(nuevaLinea.toString());
                } else {
                    arqEntero.add(cadea);
                }
            }
            //Rescribimos el archivo ya con los cambios aplicados
            try(FileWriter f = new FileWriter(arquivoUsuarios, false);
                BufferedWriter w = new BufferedWriter(f);){
                for(String a : arqEntero){
                    w.write(a);
                    w.newLine();
                }
            }catch(Exception e){
                System.out.println("Erro rescribiendo alertas: " + e);
                throw new RuntimeException(e);
            }

            System.out.println("Alertas de " +nome+ " reescritas correctamente");
        }catch(Exception e){
            System.out.println("Erro rescribiendo alertas: " + e);
            throw new RuntimeException(e);
        }
    }
}
