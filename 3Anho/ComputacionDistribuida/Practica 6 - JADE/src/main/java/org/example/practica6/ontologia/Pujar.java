package org.example.practica6.ontologia;

import jade.content.AgentAction;

public class Pujar implements AgentAction {
    private Libro libro;
    private int precio;

    public Libro getLibro() { return libro; }
    public void setLibro(Libro libro) { this.libro = libro; }

    public int getPrecio() { return precio; }
    public void setPrecio(int precio) { this.precio = precio; }
}

