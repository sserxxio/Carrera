package org.example.practica5b;

import java.io.Serializable;

//Esta clase nos sirve para mandar als alertas entre el servidor y el cliente
public class Alerta implements Serializable {

    public String user;
    public String empresa;
    public double valor;
    public boolean compra;

    public Alerta(String User, String Empresa, double Valor, boolean Compra){
        user = User;
        empresa = Empresa;
        valor = Valor;
        compra = Compra;
    }
}
