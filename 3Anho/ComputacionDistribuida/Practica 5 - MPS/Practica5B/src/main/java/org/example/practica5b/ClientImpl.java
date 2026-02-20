package org.example.practica5b;

import javafx.application.Platform;
import javafx.fxml.FXMLLoader;
import javafx.scene.Scene;
import javafx.stage.Stage;

import java.io.IOException;
import java.rmi.RemoteException;
import java.rmi.server.UnicastRemoteObject;
import java.util.ArrayList;
import java.util.Map;

public class ClientImpl extends UnicastRemoteObject implements ClientInt {

    private String nombre;
    private MainController controller;

    public ClientImpl(String nombre, MainController controller) throws RemoteException {
        super();
        this.nombre = nombre;
        this.controller = controller;
    }

    public String getNombre() throws RemoteException{
        return nombre;
    }

    //Manda los valores de cada empresa a la ventana
    public void setValores(Map<String, Double> valores) throws RemoteException{
        controller.setValores(valores);
    }

    //Manda las alertas a la ventana para ponerse en la lista
    public void setAlertas(ArrayList<Alerta> alertasNuevas){
        controller.setAlertas(alertasNuevas);
    }

    //Al activarse una alerta, crea una ventana
    public void crearAlerta(Alerta alerta) throws Exception {
        Platform.runLater(() ->{

            //Crea la ventana de alerta
            FXMLLoader loader = new FXMLLoader(getClass().getResource("alerta.fxml"));
            Scene scene = null;
            try {
                scene = new Scene(loader.load(), 700, 400);
            } catch (IOException e) {
                throw new RuntimeException(e);
            }

            Stage alertaStage = new Stage();
            alertaStage.setTitle("Alerta!");
            alertaStage.setScene(scene);
            alertaStage.show();
            alertaStage.setWidth(600);


            //Le manda el texto a la alerta
            AlertaController controller = loader.getController();

            String comprar;
            if(alerta.compra){
                comprar = "Comprar";
            }else{
                comprar = "Vender";
            }

            controller.setLabel(alerta.empresa + " -->> " + comprar);
        });
    }
}