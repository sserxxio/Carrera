package org.example.practica5b;

import javafx.fxml.FXML;
import javafx.fxml.FXMLLoader;
import javafx.scene.Scene;
import javafx.scene.control.TextField;
import javafx.stage.Stage;

import java.net.InetAddress;
import java.rmi.Naming;
import java.util.ArrayList;
import java.util.Map;

public class InicioController {

    @FXML
    private TextField usuario;
    private MainController pantalla;
    private Stage escena;

    @FXML
    public void IniciarSesion(){
        String nombre = usuario.getText();

        try{
            //Creamos la ventana principal
            FXMLLoader loader = new FXMLLoader(getClass().getResource("main.fxml"));
            Scene scene = new Scene(loader.load(), 700, 400);

            Stage main = new Stage();
            main.setTitle("BolsAlert");
            main.setScene(scene);
            main.show();
            main.setWidth(600);
            main.setHeight(400);

            pantalla = loader.getController();

            //Intentamos conectarnos al servidor
            InetAddress address = InetAddress.getLocalHost();
            String ip = address.getHostAddress();
            ServerInt servidor = (ServerInt) Naming.lookup("rmi://"+ip+":1099/bolsalert");

            ClientImpl cliente = new ClientImpl(nombre, pantalla);

            //En cuanto cerremos la ventana, le mandamos al servidor que nos desconectamos
            main.setOnCloseRequest(event -> {
                try {
                    servidor.borrarCliente(cliente);
                    Thread.sleep(500);
                    System.exit(0);
                } catch (Exception e) {
                }
            });

            //Mandamos al cliente, nos devuelve los valores de bolsa actuales y se lo pasamos todo a la pantalla principal
            Map<String, Double> valores = servidor.novoUsuario(cliente);
            pantalla.setUser(nombre,servidor, valores);

            //Cerramos la ventana
            escena.close();

        } catch (Exception e) {
            throw new RuntimeException(e);
        }
    }

    //Se usa para que se pueda cerrar a si misma mas en el inicio de sesion
    public void setEscena(Stage escena){
        this.escena = escena;
    }
}
