package org.example.practica6.ontologia;

import jade.content.Predicate;

public class Adjudicar implements Predicate {

    private Libro libro;
    private int precioFinal;

    public Libro getLibro() {
        return libro;
    }

    public void setLibro(Libro libro) {
        this.libro = libro;
    }

    public int getPrecioFinal() {
        return precioFinal;
    }

    public void setPrecioFinal(int precioFinal) {
        this.precioFinal = precioFinal;
    }
}