package org.example;

import org.example.calculator.*;
import org.example.analizador.*;
import jakarta.xml.ws.Endpoint;

public class Server {
    public static void main(String[] args) {
        Calculator c = new CalculatorImpl();
        String address = "http://localhost:8080/calculator";
        Endpoint.publish(address, c);

        Analizador a = new AnalizadorImpl();
        address = "http://localhost:8081/analizador";
        Endpoint.publish(address, a);

        System.out.println("Servicios subidos correctamente");
    }
}
