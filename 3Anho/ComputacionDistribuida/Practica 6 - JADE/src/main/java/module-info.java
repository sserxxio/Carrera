module org.example.practica6 {
    requires javafx.controls;
    requires javafx.fxml;

    requires org.controlsfx.controls;
    requires net.synedra.validatorfx;
    requires jade;
    requires javafx.graphics;

    exports org.example.practica6;
    opens org.example.practica6 to javafx.fxml;
    exports org.example.practica6.ontologia to jade;
}