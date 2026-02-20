package Montecarlo;

import java.rmi.*;
import java.rmi.registry.Registry;
import java.rmi.registry.LocateRegistry;
import java.net.*;
import java.io.*;

public class MontecarloServer {
	
	public static void main(String[] args) {
		
		InputStreamReader is = new InputStreamReader(System.in);
		BufferedReader br = new BufferedReader(is);
		String puerto, URLRegistro;
		try
		{
			System.out.println("Introduzca puerto:");
			puerto = (br.readLine()).trim();
			int RMIPortNum = Integer.parseInt(puerto);
			startRegistry(RMIPortNum);
			
			URLRegistro = "rmi://localhost:" + puerto + "/montecarlo";
			MontecarloImp exportedObj;
			String URLObject;
			
			//Crea objeto servidor y lo sube al RMI
			exportedObj = new MontecarloImp();
			URLObject = URLRegistro + "/m";
			Naming.rebind(URLObject, exportedObj);
			
			//Lista los objetos del registro
			System.out.println ("Servidor registrado, el registro contiene por ahora:");
			listRegistry(URLRegistro); 
			System.out.println("Server listo");
		}
		catch (Exception re) {
			System.out.println("Error en server: " + re);
		}
	}

	private static void startRegistry(int RMIPortNum) throws RemoteException
	{
		//Si ya hay registro, lo obtiene
		try {
			Registry registry = LocateRegistry.getRegistry(RMIPortNum);
			registry.list( );
		}
		//Si no hay registro, lo crea
		catch (RemoteException e) { 

			System.out.println("Registro RMI no encontrado en el puerto: " + RMIPortNum);
			Registry registry = LocateRegistry.createRegistry(RMIPortNum);
			System.out.println("Registro RMI creado en el puerto: " + RMIPortNum);
		}
	}
	
	private static void listRegistry(String registryURL) throws RemoteException, MalformedURLException
	{
		System.out.println("El registro " + registryURL + " contiene: ");
		String [ ] names = Naming.list(registryURL);
		
		for (int i=0; i < names.length; i++)
			System.out.println(names[i]);
	}
}
