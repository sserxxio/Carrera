module org.example.practica5b {
    requires javafx.controls;
    requires javafx.fxml;

    requires org.controlsfx.controls;
    requires net.synedra.validatorfx;
    requires org.seleniumhq.selenium.api;
    requires org.seleniumhq.selenium.chrome_driver;
    requires java.rmi;
    requires javafx.graphics;
    requires org.seleniumhq.selenium.firefox_driver;

    opens org.example.practica5b to javafx.fxml;
    exports org.example.practica5b;
}