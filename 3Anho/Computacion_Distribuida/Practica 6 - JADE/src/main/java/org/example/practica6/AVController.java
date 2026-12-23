package org.example.practica6;

import jade.wrapper.AgentController;
import jade.wrapper.StaleProxyException;
import javafx.fxml.FXML;
import javafx.scene.control.TextArea;
import javafx.stage.Stage;

public class AVController {

    @FXML
    private TextArea logArea;
    private AgentController agente;
    private Stage escena;

    @FXML
    protected void cerrar() {

        try{
            agente.putO2AObject(new SalirSubastaComando(), AgentController.ASYNC);
        } catch (StaleProxyException e) {}

        escena.close();
    }

    @FXML
    protected void log(String cadena){
        logArea.appendText(cadena + "\n");
    }

    public void setParams(AgentController agenteN, Stage escenaN){
        agente = agenteN;
        escena = escenaN;

        escena.setOnCloseRequest(event -> {
            try {
                agente.putO2AObject(new SalirSubastaComando(), AgentController.ASYNC);
            } catch (Exception e) {}
        });
    }
}
