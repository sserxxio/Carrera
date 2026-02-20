package org.example.practica5b;

import javafx.application.Platform;
import javafx.fxml.FXML;
import javafx.fxml.FXMLLoader;
import javafx.scene.Scene;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.control.ScrollPane;
import javafx.scene.layout.VBox;
import javafx.stage.Stage;

import java.io.IOException;
import java.rmi.RemoteException;
import java.util.ArrayList;
import java.util.Map;

public class MainController {

    private String nombre;
    private ServerInt servidor;
    private AnadirController anadirController;
    private Map<String, Double> valores;
    private ArrayList<Alerta> alertas;
    private Alerta alertaBorrar = null;

    @FXML
    private ScrollPane scrollAlertas;
    @FXML
    private VBox vboxAlertas;
    @FXML
    private Label warningLabel;


    @FXML
    protected void onAnadirButtonClick() throws IOException {

        //Creamos la ventana de añadir alertas
        FXMLLoader loader = new FXMLLoader(getClass().getResource("anadir-alerta.fxml"));
        Scene scene = new Scene(loader.load(), 700, 400);

        Stage crearAlerta = new Stage();
        crearAlerta.setTitle("Crear Alerta");
        crearAlerta.setScene(scene);
        crearAlerta.show();

        crearAlerta.setWidth(600);
        crearAlerta.setHeight(400);

        //Le mandamos los valores y parametros necesarios a la ventana
        anadirController = loader.getController();
        anadirController.setValores(valores);
        anadirController.setParams(servidor, nombre, crearAlerta);
    }

    //Desde el inicio de sesion, recogemos los valores
    public void setUser(String name, ServerInt server, Map<String, Double> valoresNuevos){
        this.nombre = name;
        this.servidor = server;
        valores = valoresNuevos;
    }

    //Actualizamso los valores de las empresas
    public void setValores(Map<String, Double> valoresNuevos){
        valores = valoresNuevos;
    }

    //Ponemos las alertas en la lista para poder visualizarlas y eliminarlas
    public void setAlertas(ArrayList<Alerta> alertasNuevas){
        Platform.runLater(() ->{
            alertas = alertasNuevas;
            String compra;
            vboxAlertas.getChildren().clear();
            for(Alerta alerta : alertas){
                if(alerta.compra){
                    compra = "Compra";
                }else{
                    compra = "Venta";
                }

                Button button = new Button(alerta.empresa + " -> " + alerta.valor + "|" + compra);
                button.setOnAction(event -> {
                    setAlertaBorrar(alerta);
                });
                button.setPrefWidth(scrollAlertas.getWidth());
                vboxAlertas.getChildren().add(button);
            }
        });
    }

    //Al darle al boton de cada empresa, se selecciona para ser eliminada
    @FXML
    public void setAlertaBorrar(Alerta alert){
        alertaBorrar = alert;
    }

    //Se elimina la alerta y se envia al servidor
    @FXML
    public void borrarAlerta() throws RemoteException {
        if(alertaBorrar == null){
            warningLabel.setText("Seleccione primero una alerta");
            return;
        }
        servidor.nuevaAlerta(alertaBorrar,false);
    }
}
