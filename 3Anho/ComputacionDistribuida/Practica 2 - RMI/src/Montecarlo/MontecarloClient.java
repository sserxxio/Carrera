package Montecarlo;

import java.util.ArrayList;
import java.io.*;
import java.rmi.Naming;
import java.util.concurrent.atomic.AtomicInteger;


public class MontecarloClient {

   public static void main(String args[]) {
      try {

    	  //Creamos variables
    	  int RMIPort;         
    	  String hostName;
    	  InputStreamReader is = new InputStreamReader(System.in);
    	  BufferedReader br = new BufferedReader(is);
    	  MontecarloThread hilo;
    	  
    	  int threadNum = 0;
    	  while(threadNum < 1) {
    		  System.out.println("Introduzca el numero de servidores a utilizar (Mas de 0):");
        	  String linea = br.readLine();
        	  threadNum = Integer.parseInt(linea);  
    	  }
    	  
    	  System.out.println("Introduzca el numero de operaciones a realizar:");
    	  String linea = br.readLine();
    	  int quantity = Integer.parseInt(linea);
		 
    	  //Creamos todos los hilos y los guardamos en una lista, a la vez que los ejecutamos
    	  ArrayList<MontecarloThread> hilosList = new ArrayList<>();
    	  for(int i = 0; i < threadNum; i++) {
    		  
    		  System.out.println("Introduzca el nombre del host de registro " + i +" (localhost):");
        	  hostName = br.readLine();
        	  System.out.println("Introduzca el puerto en el que esta:");
        	  String portNum = br.readLine();
        	  RMIPort = Integer.parseInt(portNum);
    		 
        	  String registryURL = "rmi://" + hostName + ":" + portNum + "/montecarlo";
    		  
    		  hilo = new MontecarloThread(registryURL + "/m",(quantity / threadNum));
    		  hilosList.add(hilo);
    		  hilo.start();
    	  }
		 
    	  //Esperamos a que acaben
    	  for (MontecarloThread t : hilosList) {
    		    t.join(); // espera a que termine
    	  }

    	  //Una vez acaban todos los hilos, conseguimos el numero de pares y hacemos los calculos
    	  double suma = 0;
    	  for(int i = 0; i < hilosList.size(); i++) {
    		  suma += hilosList.get(i).res;
    	  }
    	      	  suma = suma / quantity * 4;
           
    	  System.out.println("Acabo, la respuesta es " + suma);
      } // end try 
      catch (Exception e) {
         System.out.println("Excepcion en cliente: " + e);
      } 
   }
}