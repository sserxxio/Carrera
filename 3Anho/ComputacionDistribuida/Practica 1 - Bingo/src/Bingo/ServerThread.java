package Bingo;

import java.net.*;

public class ServerThread extends Thread {

	private MulticastSocket socket;
	private ServerBingo server;
	
	public ServerThread(String Name, MulticastSocket multiSocket, ServerBingo Server)
	{
		super(Name);
		this.socket = multiSocket;
		this.server = Server;
	}
	
	public void run()
	{
        byte[] buffer = new byte[1024];
        
		while(true)
		{
			try {

                DatagramPacket paquete = new DatagramPacket(buffer, buffer.length);
                socket.receive(paquete);
                String mensaje = new String(paquete.getData(), 0, paquete.getLength());
                
				if(mensaje.equalsIgnoreCase("bingo")) {
					server.Cerrar();
					return;
				}
			} catch (Exception e) {
				// TODO Auto-generated catch block
				e.printStackTrace();
			}
		}
	}
}
