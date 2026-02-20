package org.example.practica5b;

import org.openqa.selenium.By;
import org.openqa.selenium.WebDriver;
import org.openqa.selenium.WebElement;
import org.openqa.selenium.firefox.FirefoxDriver;
import org.openqa.selenium.firefox.FirefoxOptions;

import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.net.InetAddress;
import java.net.MalformedURLException;
import java.rmi.Naming;
import java.rmi.RemoteException;
import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

import static java.lang.System.exit;

public class ScraperBME {

    //ArrayList<Alerta> alertas = new ArrayList<>();
    private final static String QUEUE_NAME = "mi_cola_objeto";

    public static void main(String[] args) throws Exception {

        Map<String, Double> valores = new HashMap<>();

        //Creamos el driver de Firefox con las opciones necesarias
        FirefoxOptions options = new FirefoxOptions();
        options.setBinary("/snap/firefox/current/usr/lib/firefox/firefox");
        options.addArguments("-headless"); // modo sin ventana

        WebDriver driver = new FirefoxDriver(options);

        //Nos conectamos a la pagina de bolsas y mercados
        String url = "https://www.bolsasymercados.es/bme-exchange/es/Mercados-y-Cotizaciones/Acciones/Mercado-Continuo/Precios/mercado-continuo";
        driver.get(url);

        //Subimos el objeto servidor
        ServerImpl servidor = new ServerImpl();
        try {
            startRegistry(1099);
            String registryURL = "rmi://127.0.0.1:1099/bolsalert";
            Naming.rebind(registryURL, servidor);
            System.out.println("O servidor rexistrouse exitosamente. Contido actual do rexistro:");
            listRegistry(registryURL);
            System.out.println("Servidor listo.");
            System.out.println("-----------------------------------------------------------------------------");
        }catch(Exception e) {
            System.out.print("Erro: " + e.getMessage());
            exit(1);
        }

        //Tenemos que esperar porque la pagina tarda en cargar la tabla, si se espera menos tiempo no se consiguen los valores
        System.out.println("Esperamos 15 segundos hasta que cargue la pagina...");

        while(true){

            //Refrescamos la pagina y esperamos un poco a que carguen los datos
            driver.navigate().refresh();
            Thread.sleep(15000);
            //Conseguimos la tabla
            List<WebElement> filas = driver.findElements(By.cssSelector("table tbody tr"));

            //La recorremos fila a fila
            for (WebElement fila : filas) {
                List<WebElement> celdas = fila.findElements(By.tagName("td"));

                //Si la fila está vacía la saltamos
                if (celdas.size() == 0)
                    continue;

                //Si no, conseguimos su empresa y su valor
                String nomeAccion = celdas.get(0).getText();
                double valorAccion = Double.parseDouble(celdas.get(1).getText().replace(',','.'));
                valores.put(nomeAccion,valorAccion);
            }
            servidor.setValores(valores);
            System.out.println("Valores actualizados.");

            //Esperamos un minuto hasta la siguiente iteracion, como ya esperamos antes 15 segundos, esta vez esperamos 45
            Thread.sleep(45000);
        }

        //Cerramos
        //driver.quit();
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

