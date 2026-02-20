package Bingo;

import java.net.*;
import java.util.ArrayList;
import java.util.concurrent.TimeUnit;

public class ServerBingo {

	private DatagramSocket dataSocket;
	private MulticastSocket multiSocket;
	private InetAddress direccion;
	
	private ServerThread hilo;
	
	private ArrayList<Integer> bolas;
	private int puerto = 6789;
	private String IP = "225.0.0.100";
	private boolean bingo;
	
	public ServerBingo() throws Exception
	{
		dataSocket = new DatagramSocket();
		direccion = InetAddress.getByName(IP);
		multiSocket = new MulticastSocket(puerto);
		
		InetSocketAddress grupo = new InetSocketAddress(direccion, puerto);
		NetworkInterface red = NetworkInterface.getByInetAddress(InetAddress.getLocalHost());
	    multiSocket.joinGroup(grupo, red);
	    
		hilo = new ServerThread("Hilo",multiSocket,this);
		
		//Inicializamos el array de bolas
		bolas = new ArrayList<>();
		for(int i = 1; i <= 90; i++) {
			bolas.add(i);
		}
	}
	
	public void play() throws Exception
	{	
		Integer randomNum = 0;
		Integer bola = 0;
		bingo = false;
		DatagramPacket paquete;
		String mensaje;
		
		//Comenzamos el hilo paralelo que lee si alguien grita bingo
		hilo.start();
		
		//El bucle se acaba cuando no haya mas bolas o cuando se cante bingo
		System.out.println("Comienza el bingo!");
		while(!bolas.isEmpty() && !bingo)
		{
			//Conseguir bola
			randomNum = (int)(Math.random() * bolas.size()); //0 a 89, 88, 87...
			
			bola = bolas.get(randomNum);
			bolas.remove(bola);
			
			//Mandar mensaje
			mensaje = bola.toString();
            paquete = new DatagramPacket(mensaje.getBytes(), mensaje.length(), direccion, puerto);
            dataSocket.send(paquete);
            System.out.println("Bola: " + mensaje);

			TimeUnit.SECONDS.sleep(1);
		}
	}
	
	public void Cerrar()
	{
		bingo = true;
		System.out.println("Alguien grito bingo, se acaba el juego!");
	}
}
