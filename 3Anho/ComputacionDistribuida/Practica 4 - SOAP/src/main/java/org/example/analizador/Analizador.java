package org.example.analizador;

import jakarta.jws.WebMethod;
import jakarta.jws.WebParam;
import jakarta.jws.WebResult;
import jakarta.jws.WebService;

@WebService(name = "Analizador")
public interface Analizador {

    @WebMethod(operationName = "numPalabras")
    @WebResult(name = "resultado")
    int numPalabras(@WebParam(name = "texto") String texto);

    @WebMethod(operationName = "numChar")
    @WebResult(name = "resultado")
    int numChar(@WebParam(name = "texto") String texto);

    @WebMethod(operationName = "numFrases")
    @WebResult(name = "resultado")
    int numFrases(@WebParam(name = "texto") String texto);

    @WebMethod(operationName = "numPalabraEspecifica")
    @WebResult(name = "resultado")
    int numPalabraEspecifica(
            @WebParam(name = "texto") String texto,
            @WebParam(name = "palabra") String palabra
    );

    @WebMethod(operationName = "palabraMasUsada")
    @WebResult(name = "palabra")
    String palabraMasUsada(@WebParam(name = "texto") String texto);

    @WebMethod(operationName = "palabraMenosUsada")
    @WebResult(name = "palabra")
    String palabraMenosUsada(@WebParam(name = "texto") String texto);

    @WebMethod(operationName = "reemplazarPalabra")
    @WebResult(name = "textoModificado")
    String reemplazarPalabra(
            @WebParam(name = "texto") String texto,
            @WebParam(name = "palabraBuscada") String palabraBuscada,
            @WebParam(name = "reemplazo") String reemplazo
    );
}
