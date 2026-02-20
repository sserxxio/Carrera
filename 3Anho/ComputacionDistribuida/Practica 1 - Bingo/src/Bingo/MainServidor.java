package Bingo;

public class MainServidor {

	public static void main(String[] args) {
		
		try {
			ServerBingo servidor = new ServerBingo();
			servidor.play();
		} catch (Exception e) {
			e.printStackTrace();
		}
	}
}