package org.example.practica5b;

import javafx.fxml.FXML;
import javafx.scene.control.*;
import javafx.scene.layout.VBox;
import javafx.stage.Stage;

import java.rmi.RemoteException;
import java.util.ArrayList;
import java.util.Map;
import java.util.Set;

public class AnadirController {

    @FXML
    private VBox vboxEmpresas;
    @FXML
    private ScrollPane scrollEmpresas;
    @FXML
    private TextField valorText;
    @FXML
    private CheckBox checkVenta;
    @FXML
    private CheckBox checkCompra;
    @FXML
    private Label warningLabel;

    private Stage escena;
    private ServerInt servidor;
    private String user;
    private Map<String, Double> valores;
    private String empresa = null;
    private boolean compra = false;


    //Le mandamos los valores para la tabla
    public void setValores(Map<String, Double> valoresNuevos){

        valores = valoresNuevos;
        vboxEmpresas.getChildren().clear();
        Set<String> keys = valores.keySet();

        //Creamos un boton por empresa con cada valor
        for (String empresa : keys) {
            Button button = new Button(empresa + " | " + valores.get(empresa));
            button.setOnAction(event -> {
                setEmpresa(empresa);
            });
            button.setPrefWidth(scrollEmpresas.getWidth());
            vboxEmpresas.getChildren().add(button);
        }
    }

    //Guardamos el usuario y servidor para poder mandar las alertas y la escena para cerrarse a si misma
    public void setParams(ServerInt server, String user, Stage escena){
        servidor = server;
        this.user = user;
        this.escena = escena;
    }

    //Al darle a un boton, guardamos la empresa
    private void setEmpresa(String empresaBoton){
        empresa = empresaBoton;
    }

    //Dos funciones para controlar los checks de compra y venta
    @FXML
    private void setVenta(){
        if(checkVenta.isSelected()){
            checkCompra.setSelected(false);
            compra = false;
            return;
        }
        checkCompra.setSelected(true);
        compra = true;
    }
    @FXML
    private void setCompra(){
        if(checkCompra.isSelected()){
            checkVenta.setSelected(false);
            compra = true;
            return;
        }
        checkVenta.setSelected(true);
        compra = false;
    }


    @FXML
    private void anadirAlerta(){

        //Hacemos las comprobaciones necesarias para ver si todos los campos estan bien
        if(empresa == null){
            warningLabel.setText("Seleccione una empresa");
            return;
        }

        String valor = valorText.getText();
        if(valor.isBlank()){
            warningLabel.setText("Introduzca un valor");
            return;
        }

        double valorD;
        try{
            valorD = Double.parseDouble(valor);
        } catch (NumberFormatException e) {
            warningLabel.setText("El valor tiene que ser un numero");
            return;
        }

        //Si pasa todas las comprobaciones, crea una alerta y se la manda al servidor, luego se cierra
        try{
            Alerta alerta = new Alerta(user,empresa,valorD,compra);
            servidor.nuevaAlerta(alerta,true);
            escena.close();
        } catch (RemoteException e) {
            warningLabel.setText("No se pudo enviar la alerta");
            throw new RuntimeException(e);
        }
    }
}
