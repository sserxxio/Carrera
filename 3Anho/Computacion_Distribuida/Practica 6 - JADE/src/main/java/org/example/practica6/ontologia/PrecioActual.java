package org.example.practica6.ontologia;

import jade.content.Predicate;

public class PrecioActual implements Predicate {
    private Libro libro;
    private int precio;

    public Libro getLibro() { return libro; }
    public void setLibro(Libro libro) { this.libro = libro; }

    public int getPrecio() { return precio; }
    public void setPrecio(int precio) { this.precio = precio; }
}

