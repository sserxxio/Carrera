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

public class CompradorController {

    @FXML
    private Label warningText;
    @FXML
    private TextField libroField;
    @FXML
    private TextField precioField;

    @FXML
    protected void crearAgente() throws StaleProxyException, IOException {

        String libro = libroField.getText();
        String precio = precioField.getText();
        int precioInt;

        //Comprobamos que los valores estan bien
        if(libro.isBlank() || precio.isBlank()){
            warningText.setText("Rellene ambos campos");
            return;
        }

        try{
            precioInt = Integer.parseInt(precio);
        } catch (NumberFormatException e) {
            warningText.setText("El precio tiene que ser un numero");
            return;
        }

        //Creamos la ventana del agente
        FXMLLoader loader = new FXMLLoader(getClass().getResource("ventana-ac.fxml"));
        Scene scene = new Scene(loader.load(), 700, 400);

        Stage ventanaAgente = new Stage();
        ventanaAgente.setTitle("Buscando " + libro);
        ventanaAgente.setScene(scene);
        ventanaAgente.show();
        ventanaAgente.setWidth(600);
        ventanaAgente.setHeight(400);

        ACController controlador = loader.getController();

        //Ponemos los valores como argumentos al agente
        Object[] args = { libro, precioInt, controlador };

        //Nos unimos al contenedor
        Runtime rt = Runtime.instance();
        Profile p = new ProfileImpl();
        p.setParameter(Profile.MAIN_HOST, "localhost");
        p.setParameter(Profile.MAIN_PORT, "1099");
        ContainerController container = rt.createAgentContainer(p);

        //Creamos el agente y lo comenzamos
        String agentName = "buyer-" + System.currentTimeMillis();
        AgentController buyer =
            container.createNewAgent(
                    agentName,
                    "org.example.practica6.AgenteComprar",
                    args
            );

        buyer.start();
        controlador.setParams(buyer, ventanaAgente);
    }
}
