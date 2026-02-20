package org.example.calculator;

import jakarta.jws.WebMethod;
import jakarta.jws.WebParam;
import jakarta.jws.WebResult;
import jakarta.jws.WebService;

@WebService()
public interface Calculator {

    @WebMethod(operationName = "suma")
    @WebResult(name = "resultado")
    int sum(@WebParam(name = "sumando1") int a, @WebParam(name = "sumando2") int b);

    @WebMethod(operationName = "resta")
    @WebResult(name = "resultado")
    int sub(@WebParam(name = "minuendo") int a, @WebParam(name = "sustraendo") int b);

    @WebMethod(operationName = "multiplicacion")
    @WebResult(name = "resultado")
    int mult(@WebParam(name = "factor1") int a, @WebParam(name = "factor2") int b);

    @WebMethod(operationName = "division")
    @WebResult(name = "resultado")
    double div(@WebParam(name = "dividendo") int a, @WebParam(name = "divisor") int b);

    @WebMethod(operationName = "potencia")
    @WebResult(name = "resultado")
    int pow(@WebParam(name = "base") int a);

    @WebMethod(operationName = "raizCuadrada")
    @WebResult(name = "resultado")
    double sqrt(@WebParam(name = "radical") int a);

    @WebMethod(operationName = "logaritmoNeperiano")
    @WebResult(name = "resultado")
    double ln(@WebParam(name = "numero") int a);

    @WebMethod(operationName = "maximo")
    @WebResult(name = "resultado")
    int max(@WebParam(name = "numeros") int[] nums);

    @WebMethod(operationName = "minimo")
    @WebResult(name = "resultado")
    int min(@WebParam(name = "numeros") int[] nums);

    @WebMethod(operationName = "media")
    @WebResult(name = "resultado")
    double mean(@WebParam(name = "numeros") int[] nums);

    @WebMethod(operationName = "mediana")
    @WebResult(name = "resultado")
    double median(@WebParam(name = "numeros") int[] nums);

    @WebMethod(operationName = "moda")
    @WebResult(name = "resultado")
    int trend(@WebParam(name = "numeros") int[] nums);

    @WebMethod(operationName = "desviacionTipica")
    @WebResult(name = "resultado")
    double dev(@WebParam(name = "numeros") int[] nums);
}
