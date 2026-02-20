package org.example.practica5b;

import java.rmi.Remote;
import java.rmi.RemoteException;
import java.util.ArrayList;
import java.util.Map;

public interface ClientInt extends Remote {
    public String getNombre() throws RemoteException;
    public void setValores(Map<String, Double> valores) throws RemoteException;
    public void setAlertas(ArrayList<Alerta> alertasNuevas) throws RemoteException;;
    public void crearAlerta(Alerta alerta) throws Exception;
}
