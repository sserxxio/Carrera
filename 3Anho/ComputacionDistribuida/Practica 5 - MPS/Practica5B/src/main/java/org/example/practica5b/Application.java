package org.example.practica5b;

import javafx.fxml.FXMLLoader;
import javafx.scene.Scene;
import javafx.stage.Stage;

import java.io.IOException;

public class Application extends javafx.application.Application {

    //Crea la ventana inicial
    @Override
    public void start(Stage stage) throws IOException {
        FXMLLoader fxmlLoader = new FXMLLoader(Application.class.getResource("inicio-sesion.fxml"));
        Scene scene = new Scene(fxmlLoader.load(), 320, 240);
        stage.setTitle("BolsAlert");
        stage.setScene(scene);
        stage.show();

        InicioController inicio = fxmlLoader.getController();
        inicio.setEscena(stage);
    }
}
