package Montecarlo;

import java.rmi.Naming;
import java.util.concurrent.atomic.AtomicInteger;

public class MontecarloThread extends Thread {

	private String URL;
	private int quantity;
	public int res;
	
	public MontecarloThread(String URLarg, int quantity)
	{
		super("montecarlo");
		this.URL = URLarg;
		this.quantity = quantity;
	}
	
	public void run()
	{

		try {
		//Conseguimos cada objeto del registro, dependiendo del numero
		MontecarloInt obj = (MontecarloInt)Naming.lookup(URL);
		
		//Calculamos el numero de pares que cumplen
		res = obj.calculate(quantity);
		
		} catch (Exception e) {
			// TODO Auto-generated catch block
			e.printStackTrace();
		}
		
	}
}
