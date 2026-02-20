package Montecarlo;

import java.rmi.*;
import java.util.*;
import java.rmi.server.*;

public class MontecarloImp extends UnicastRemoteObject
	implements MontecarloInt{
	
	public MontecarloImp() throws RemoteException {
		super( );
	}
  
	public int calculate(int n) throws RemoteException
	{
		Random ran = new Random(System.currentTimeMillis());
		int i; int j = 0;
		for(i = 0; i<n; i++) {
			double num1 = ran.nextDouble();
			double num2 = ran.nextDouble();	
			double res = num1 * num1 + num2 * num2;
			if(res <= 1) {
				j++;
			}
		}

		return j;
	}
}