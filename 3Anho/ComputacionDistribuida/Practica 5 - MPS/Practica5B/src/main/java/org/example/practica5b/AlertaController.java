package org.example.practica5b;

import javafx.fxml.FXML;
import javafx.scene.control.Label;

//Controlador de los PopUps de alertas, sirve para mandarles el texto
public class AlertaController {

    @FXML
    private Label label;

    public void setLabel(String text){
        label.setText(text);
    }
}
