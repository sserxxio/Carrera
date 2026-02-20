package Montecarlo;
import java.rmi.*;


public interface MontecarloInt extends Remote {

	public int calculate(int n) throws RemoteException;
}
