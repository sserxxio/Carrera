package org.example;

import java.io.*;
import java.rmi.RemoteException;
import java.rmi.server.UnicastRemoteObject;
import java.security.SecureRandom;
import java.util.*;

public class ServerImpl extends UnicastRemoteObject implements ServerInt{

    private Map<String, Double> valores;
    private ArrayList<Alerta> alertas;
    private HashMap<String, ClientImpl> clientes;

    private static String arquivoUsuarios = "usuarios.txt";

	public ServerImpl() throws RemoteException {
        super( );
        clientes = new HashMap<>();
        alertas = new ArrayList<>();
    }

    public void setValores(Map<String, Double> newValores){
        valores = newValores;

        for(Alerta alerta : alertas){
            double valorAct = valores.get(alerta.empresa);

            if(valorAct > alerta.valor && !alerta.compra){
                //notificar usuario venta
            } else if (valorAct < alerta.valor && alerta.compra) {
                //notificar usuario compra
            }
        }
    }

    public void novoUsuario(String nome, ClientImpl clienteNuevo){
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
    }

    //Función para comprobar si el nombre de un usuario dado ya está registrado en el archivo
    private boolean usuarioExiste(String nome) throws Exception{
        String cadea;
        File arq = new File(arquivoUsuarios);
        if(!arq.exists()) return false;

        FileReader f = new FileReader(arquivoUsuarios);
        BufferedReader b = new BufferedReader(f);
        while((cadea = b.readLine())!=null){
            if(cadea.startsWith(nome+"|")) return true;
        }
        return false;
    }

    public void nuevaAlerta(String nome, String empresa, double valor, boolean compra, boolean anadir){
        Alerta newAlerta = new Alerta(nome,empresa,valor,compra);
        try{
            reescribirAlertas(newAlerta,anadir);
        } catch (RemoteException e) {
            System.out.println("Error reescribiendo alerta: ");
            throw new RuntimeException(e);
        }

    }

    //Reescribir la lista de alertas de un usuario
    public void reescribirAlertas(Alerta nuevaAlerta, boolean anadir) throws java.rmi.RemoteException{
        try {

            //Quitamos la alerta de la lista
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
                String[] partes = cadea.split("\\:");

                //Comprobamos si el nombre encontrado coindice con el del usuario a modificar
                if (partes[0].equals(nome)) {
                    String[] partes2 = partes[1].split("\\|");
                    alertasUsuario.addAll(Arrays.asList(partes2));

                    if (anadir && !alertasUsuario.contains(alertaTexto)) alertasUsuario.add(alertaTexto);  //Añadimos el amigo a la lista
                    else if (!anadir) alertasUsuario.remove(alertaTexto); //Quitamos al amigo de la lista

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
            }

        }catch(Exception e){
            System.out.println("Error rescribiendo alertas: " + e);
        }
    }

    private class Alerta{

        public String user;
        public String empresa;
        public double valor;
        public boolean compra;

        public Alerta(String User, String Empresa, double Valor, boolean Compra){
            user = User;
            empresa = Empresa;
            valor = Valor;
            compra = Compra;
        }
    }
}
