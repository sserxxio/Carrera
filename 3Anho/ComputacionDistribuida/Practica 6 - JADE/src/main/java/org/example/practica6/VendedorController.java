package org.example.practica6;

import jade.core.Profile;
import jade.core.ProfileImpl;
import jade.core.Runtime;
import jade.wrapper.AgentController;
import jade.wrapper.ContainerController;
import jade.wrapper.StaleProxyException;
import javafx.fxml.FXML;
import javafx.fxml.FXMLLoader;
import javafx.scene.Scene;
import javafx.scene.control.Label;
import javafx.scene.control.TextField;
import javafx.stage.Stage;

import java.io.IOException;

public class VendedorController {

    @FXML
    private Label warningText;
    @FXML
    private TextField libroField;
    @FXML
    private TextField precioField;
    @FXML
    private TextField incrementoField;

    @FXML
    protected void crearAgente() throws StaleProxyException, IOException {

        String libro = libroField.getText();
        String precio = precioField.getText();
        String incremento = incrementoField.getText();

        int precioInt;
        int incrementoInt;

        //Comprobamos que los valores estan bien
        if(libro.isBlank() || precio.isBlank() || incremento.isBlank()){
            warningText.setText("Rellene todos los campos");
            return;
        }

        try{
            precioInt = Integer.parseInt(precio);
            incrementoInt = Integer.parseInt(incremento);
        } catch (NumberFormatException e) {
            warningText.setText("El precio y el incremento tienen que ser numeros");
            return;
        }

        //Creamos la ventana del agente
        FXMLLoader loader = new FXMLLoader(getClass().getResource("ventana-av.fxml"));
        Scene scene = new Scene(loader.load(), 700, 400);

        Stage ventanaAgente = new Stage();
        ventanaAgente.setTitle("Vendiendo " + libro);
        ventanaAgente.setScene(scene);
        ventanaAgente.show();
        ventanaAgente.setWidth(600);
        ventanaAgente.setHeight(400);

        AVController controlador = loader.getController();

        //Ponemos los valores como argumentos al agente
        Object[] args = { libro, precioInt, incrementoInt, controlador };

        //Nos unimos al contenedor
        Runtime rt = Runtime.instance();
        Profile p = new ProfileImpl();
        p.setParameter(Profile.MAIN_HOST, "localhost");
        p.setParameter(Profile.MAIN_PORT, "1099");
        ContainerController container = rt.createAgentContainer(p);

        //Creamos el agente y lo comenzamos
        String agentName = "seller-" + System.currentTimeMillis();
        AgentController buyer =
            container.createNewAgent(
                    agentName,
                    "org.example.practica6.AgenteVender",
                    args
            );

        buyer.start();
        controlador.setParams(buyer, ventanaAgente);
    }
}
