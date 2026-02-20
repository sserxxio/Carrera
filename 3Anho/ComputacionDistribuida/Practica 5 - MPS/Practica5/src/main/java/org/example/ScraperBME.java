package org.example;

import com.fasterxml.jackson.databind.ObjectMapper;
import io.github.bonigarcia.wdm.WebDriverManager;
import org.openqa.selenium.By;
import org.openqa.selenium.WebDriver;
import org.openqa.selenium.WebElement;
import org.openqa.selenium.chrome.ChromeDriver;
import org.openqa.selenium.chrome.ChromeOptions;

import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.net.InetAddress;
import java.net.MalformedURLException;
import java.rmi.Naming;
import java.rmi.RemoteException;
import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;
import java.util.*;

import static java.lang.System.exit;

public class ScraperBME {

    //ArrayList<Alerta> alertas = new ArrayList<>();
    private final static String QUEUE_NAME = "mi_cola_objeto";

    public static void main(String[] args) throws Exception {

        Map<String, Double> valores = new HashMap<>();
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));

        //Configuramos y creamos el driver de chrome de selenium
        WebDriverManager.chromedriver().driverVersion("140.0.7339.80").setup();

        ChromeOptions options = new ChromeOptions();
        options.addArguments("--headless=new");
        options.addArguments("--remote-allow-origins=*");
        options.addArguments("--no-sandbox");
        options.addArguments("--disable-dev-shm-usage");
        options.addArguments("--disable-gpu");
        options.addArguments("--window-size=1920,1080");

        WebDriver driver = new ChromeDriver(options);

        //Nos conectamos a la pagina de bolsas y mercados
        String url = "https://www.bolsasymercados.es/bme-exchange/es/Mercados-y-Cotizaciones/Acciones/Mercado-Continuo/Precios/mercado-continuo";
        driver.get(url);

        ServerImpl servidor = new ServerImpl();
        try {
            //Obtemos a IP da maquina do servidor
            InetAddress address = InetAddress.getLocalHost();
            String ip = address.getHostAddress();

            //Función que rexistra o porto se non o estaba xa
            startRegistry(1099);

            //Crea o obxecto remoto
            String registryURL = "rmi://"+ip+":1099/bolsalert";
            Naming.rebind(registryURL, servidor);
            System.out.println("O servidor rexistrouse exitosamente. Contido actual do rexistro:");
            listRegistry(registryURL);
            System.out.println("Servidor listo.");
            System.out.println("-----------------------------------------------------------------------------");
        }catch(Exception e) {
            System.out.print("Erro: " + e.getMessage());
            exit(1);
        }

        System.out.println("Esperamos 15 segundos hasta que cargue la pagina...");
        Thread.sleep(15000);

        String a = new String("");
        while(!a.equalsIgnoreCase("salir")){

            //Conseguimos la tabla
            List<WebElement> filas = driver.findElements(By.cssSelector("table tbody tr"));

            //La recorremos fila a fila
            for (WebElement fila : filas) {
                List<WebElement> celdas = fila.findElements(By.tagName("td"));

                // Si la fila está vacía la saltamos
                if (celdas.size() == 0)
                    continue;

                valores.clear();
                String nomeAccion = celdas.get(0).getText();
                double valorAccion = Double.parseDouble(celdas.get(1).getText().replace(',','.'));
                valores.put(nomeAccion,valorAccion);

                // Imprimir todas las celdas
                for (WebElement celda : celdas) {
                    System.out.print(celda.getText() + " | ");
                }
                System.out.println();
            }
            servidor.setValores(valores);
            a = (br.readLine());
        }

        //Cerramos
        driver.quit();
    }

    private static void startRegistry(int RMIPortNum)
            throws RemoteException {
        try {
            Registry registry = LocateRegistry.getRegistry(RMIPortNum);
            //A seguinte chamada lanza unha excepcion se o rexistro non existe ainda
            registry.list( );
        }
        catch (RemoteException e) {
            //Este codigo executase so se non existe rexistro
            System.out.println("Non se detectou un rexistro RMI no porto " + RMIPortNum);
            Registry registry = LocateRegistry.createRegistry(RMIPortNum);
            System.out.println( "Creouse o rexistro RMI no porto " + RMIPortNum);
        }
    }

    //Lista o contido do rexistro indicado
    private static void listRegistry(String registryURL)
            throws RemoteException, MalformedURLException {
        System.out.println("O rexistro " + registryURL + " conten: ");
        String [ ] names = Naming.list(registryURL);
        for (int i=0; i < names.length; i++)
            System.out.println(names[i]);
    }
}

