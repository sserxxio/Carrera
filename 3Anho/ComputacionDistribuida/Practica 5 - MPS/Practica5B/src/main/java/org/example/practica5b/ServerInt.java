package org.example.practica5b;

import java.rmi.Remote;
import java.rmi.RemoteException;
import java.util.Map;

public interface ServerInt extends Remote {

    public Map<String, Double> novoUsuario(ClientInt clienteNuevo) throws RemoteException;
    public void nuevaAlerta(Alerta newAlerta, boolean anadir) throws RemoteException;
    public void borrarCliente(ClientInt cliente) throws RemoteException;
}
