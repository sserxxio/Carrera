package org.example;

import org.example.analizador.Analizador;
import org.example.calculator.Calculator;

import javax.xml.namespace.QName;
import jakarta.xml.ws.Service;
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.net.URI;
import java.net.URL;
import java.util.ArrayList;
import java.util.List;

public class Client {

    static void main() throws Exception {
        URL wsdlURL = URI.create("http://localhost:8080/calculator?wsdl").toURL();
        QName SERVICE_NAME = new QName("http://calculator.example.org/", "Calculator");
        Service service = Service.create(wsdlURL, SERVICE_NAME);
        Calculator calculadora = service.getPort(Calculator.class);

        wsdlURL = URI.create("http://localhost:8081/analizador?wsdl").toURL();
        SERVICE_NAME = new QName("http://analizador.example.org/", "Analizador");
        service = Service.create(wsdlURL, SERVICE_NAME);
        Analizador analizador = service.getPort(Analizador.class);


        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        String linea;
        char opcion;
        do{
            System.out.println("Elija servicio a utilizar");
            System.out.println("Calculadora [c]\nAnalizador de textos [t]\nSalir [s]\n");
            linea = br.readLine();
            opcion = linea.charAt(0);

            switch (opcion){
                case 'c':
                    opcionCalculadora(calculadora);
                    break;
                case 't':
                    opcionAnalizador(analizador);
                    break;
                default:
                    break;
            }
        }while(opcion != 's');

        System.out.println("Saliendo...");
    }

    private static void opcionCalculadora(Calculator calculadora) throws Exception {

        String linea;
        char opcion;
        int a, b, res;
        double resd;
        List<Integer> lista = new ArrayList<>();
        int[] array;

        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        do{
            System.out.println("\n---------------------------");
            System.out.println("Elija operación a realizar:");
            System.out.println("Suma [a]");
            System.out.println("Resta [b]");
            System.out.println("Multiplicación [c]");
            System.out.println("División [d]");
            System.out.println("Cuadrado [e]");
            System.out.println("Raíz cuadrada [f]");
            System.out.println("Logaritmo neperiano [g]");
            System.out.println("Máximo [h]");
            System.out.println("Mínimo [i]");
            System.out.println("Media [j]");
            System.out.println("Mediana [k]");
            System.out.println("Moda [l]");
            System.out.println("Desviación típica [m]");
            System.out.println("Salir [s]\n");

            linea = br.readLine();
            opcion = linea.charAt(0);

            switch (opcion){
                case 'a': //Suma
                    System.out.println("Introduzca dos numeros\n");
                    a = Integer.parseInt(br.readLine());
                    b = Integer.parseInt(br.readLine());
                    res = calculadora.sum(a,b);
                    System.out.println("El resultado de la suma es: " + res +"\n");
                    break;
                case 'b': //Resta
                    System.out.println("Introduzca dos numeros\n");
                    a = Integer.parseInt(br.readLine());
                    b = Integer.parseInt(br.readLine());
                    res = calculadora.sub(a,b);
                    System.out.println("El resultado de la resta es: " + res +"\n");
                    break;
                case 'c': //Multiplicacion
                    System.out.println("Introduzca dos numeros\n");
                    a = Integer.parseInt(br.readLine());
                    b = Integer.parseInt(br.readLine());
                    res = calculadora.mult(a,b);
                    System.out.println("El resultado de la multiplicacion es: " + res +"\n");
                    break;
                case 'd': //Division
                    System.out.println("Introduzca dos numeros\n");
                    a = Integer.parseInt(br.readLine());
                    b = Integer.parseInt(br.readLine());
                    resd = calculadora.div(a,b);
                    System.out.println("El resultado de la division es: " + resd +"\n");
                    break;
                case 'e': //Al cuadrado
                    System.out.println("Introduzca un numero\n");
                    a = Integer.parseInt(br.readLine());
                    res = calculadora.pow(a);
                    System.out.println("Su numero al cuadrado es: " + res +"\n");
                    break;
                case 'f': //Raiz cuadrada
                    System.out.println("Introduzca un numero\n");
                    a = Integer.parseInt(br.readLine());
                    resd = calculadora.sqrt(a);
                    System.out.println("La raiz cuadrada de su numero es: " + resd +"\n");
                    break;
                case 'g': //Ln
                    System.out.println("Introduzca un numero\n");
                    a = Integer.parseInt(br.readLine());
                    resd = calculadora.ln(a);
                    System.out.println("El logaritmo neperiano de su numero es: " + resd +"\n");
                    break;
                case 'h': //Maximo
                    System.out.println("Introduzca una lista de numeros (Introduzca 's' para acabar)\n");

                    do{
                        linea = br.readLine();
                        if(linea.charAt(0) != 's'){
                            lista.add(Integer.parseInt(linea));
                        }
                    }while(linea.charAt(0) != 's');
                    array = lista.stream().mapToInt(Integer::intValue).toArray();

                    res = calculadora.max(array);
                    System.out.println("El mayor numero de la lista es: " + res +"\n");
                    break;
                case 'i': //Minimo
                    System.out.println("Introduzca una lista de numeros (Introduzca 's' para acabar)\n");

                    do{
                        linea = br.readLine();
                        if(linea.charAt(0) != 's'){
                            lista.add(Integer.parseInt(linea));
                        }
                    }while(linea.charAt(0) != 's');
                    array  = lista.stream().mapToInt(Integer::intValue).toArray();

                    res = calculadora.min(array);
                    System.out.println("El menor numero de la lista es: " + res +"\n");
                    break;
                case 'j': //Media
                    System.out.println("Introduzca una lista de numeros (Introduzca 's' para acabar)\n");

                    do{
                        linea = br.readLine();
                        if(linea.charAt(0) != 's'){
                            lista.add(Integer.parseInt(linea));
                        }
                    }while(linea.charAt(0) != 's');
                    array  = lista.stream().mapToInt(Integer::intValue).toArray();

                    resd = calculadora.mean(array);
                    System.out.println("La media de la lista es: " + resd +"\n");
                    break;
                case 'k': //Mediana
                    System.out.println("Introduzca una lista de numeros (Introduzca 's' para acabar)\n");

                    do{
                        linea = br.readLine();
                        if(linea.charAt(0) != 's'){
                            lista.add(Integer.parseInt(linea));
                        }
                    }while(linea.charAt(0) != 's');
                    array  = lista.stream().mapToInt(Integer::intValue).toArray();

                    resd = calculadora.median(array);
                    System.out.println("La mediana de la lista es: " + resd +"\n");
                    break;
                case 'l': //Moda
                    System.out.println("Introduzca una lista de numeros (Introduzca 's' para acabar)\n");

                    do{
                        linea = br.readLine();
                        if(linea.charAt(0) != 's'){
                            lista.add(Integer.parseInt(linea));
                        }
                    }while(linea.charAt(0) != 's');
                    array  = lista.stream().mapToInt(Integer::intValue).toArray();

                    res = calculadora.trend(array);
                    System.out.println("La moda de la lista es: " + res +"\n");
                    break;
                case 'm':
                    System.out.println("Introduzca una lista de numeros (Introduzca 's' para acabar)\n");

                    do{
                        linea = br.readLine();
                        if(linea.charAt(0) != 's'){
                            lista.add(Integer.parseInt(linea));
                        }
                    }while(linea.charAt(0) != 's');
                    array  = lista.stream().mapToInt(Integer::intValue).toArray();

                    resd = calculadora.dev(array);
                    System.out.println("La desviacion tipica de la lista es: " + resd +"\n");
                    break;
                default:
                    break;
            }
        }while(opcion != 's');
    }

    private static void opcionAnalizador(Analizador analizador) throws Exception {
        String linea;
        char opcion;
        String texto, palabra, reemplazo;
        int res;
        String ress;

        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));

        do {
            System.out.println("\n---------------------------");
            System.out.println("Elija operación de análisis de texto:");
            System.out.println("Contar palabras [a]");
            System.out.println("Contar caracteres [b]");
            System.out.println("Contar frases [c]");
            System.out.println("Contar ocurrencias de una palabra [d]");
            System.out.println("Palabra más usada [e]");
            System.out.println("Palabra menos usada [f]");
            System.out.println("Reemplazar palabra [g]");
            System.out.println("Salir [s]\n");

            linea = br.readLine();
            opcion = linea.charAt(0);

            switch (opcion) {
                case 'a': //Contar palabras
                    System.out.println("Introduzca el texto a analizar:\n");
                    texto = br.readLine();
                    res = analizador.numPalabras(texto);
                    System.out.println("Número de palabras: " + res + "\n");
                    break;

                case 'b': //Contar caracteres
                    System.out.println("Introduzca el texto a analizar:\n");
                    texto = br.readLine();
                    res = analizador.numChar(texto);
                    System.out.println("Número de caracteres: " + res + "\n");
                    break;

                case 'c': //Contar frases
                    System.out.println("Introduzca el texto a analizar:\n");
                    texto = br.readLine();
                    res = analizador.numFrases(texto);
                    System.out.println("Número de frases: " + res + "\n");
                    break;

                case 'd': //Contar palabra específica
                    System.out.println("Introduzca el texto a analizar:\n");
                    texto = br.readLine();
                    System.out.println("Introduzca la palabra a buscar:\n");
                    palabra = br.readLine();
                    res = analizador.numPalabraEspecifica(texto, palabra);
                    System.out.println("La palabra \"" + palabra + "\" aparece " + res + " veces.\n");
                    break;

                case 'e': //Palabra más usada
                    System.out.println("Introduzca el texto a analizar:\n");
                    texto = br.readLine();
                    ress = analizador.palabraMasUsada(texto);
                    System.out.println("La palabra más usada es: \"" + ress + "\"\n");
                    break;

                case 'f': //Palabra menos usada
                    System.out.println("Introduzca el texto a analizar:\n");
                    texto = br.readLine();
                    ress = analizador.palabraMenosUsada(texto);
                    System.out.println("La palabra menos usada es: \"" + ress + "\"\n");
                    break;

                case 'g': //Reemplazar palabra
                    System.out.println("Introduzca el texto:\n");
                    texto = br.readLine();
                    System.out.println("Introduzca la palabra a reemplazar:\n");
                    palabra = br.readLine();
                    System.out.println("Introduzca el texto de reemplazo:\n");
                    reemplazo = br.readLine();
                    ress = analizador.reemplazarPalabra(texto, palabra, reemplazo);
                    System.out.println("Texto resultante:\n" + ress + "\n");
                    break;
                default:
                    break;
            }
        } while (opcion != 's');
    }
}
