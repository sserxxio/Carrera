package org.example.analizador;

import jakarta.jws.WebService;
import java.util.*;

@WebService(
        endpointInterface = "org.example.analizador.Analizador",
        serviceName = "Analizador"
)
public class AnalizadorImpl implements Analizador {

    @Override
    public int numPalabras(String texto) {
        if (texto == null || texto.isBlank()) return 0;
        String[] palabras = texto.trim().split("\\s+");
        return palabras.length;
    }

    @Override
    public int numChar(String texto) {
        if (texto == null) return 0;
        return texto.length();
    }

    @Override
    public int numFrases(String texto) {
        if (texto == null || texto.isBlank()) return 0;
        String[] frases = texto.split("[.!?]+");
        int count = 0;
        for (String frase : frases) {
            if (!frase.trim().isEmpty()) count++;
        }
        return count;
    }

    @Override
    public int numPalabraEspecifica(String texto, String palabra) {
        if (texto == null || palabra == null || texto.isBlank() || palabra.isBlank()) return 0;
        String[] palabras = texto.toLowerCase().split("\\W+");
        int count = 0;
        for (String p : palabras) {
            if (p.equals(palabra.toLowerCase())) count++;
        }
        return count;
    }

    @Override
    public String palabraMasUsada(String texto) {
        if (texto == null || texto.isBlank()) return "";

        Map<String, Integer> frecuencia = contarFrecuenciaPalabras(texto);
        if (frecuencia.isEmpty()) return "";

        return Collections.max(frecuencia.entrySet(), Map.Entry.comparingByValue()).getKey();
    }

    @Override
    public String palabraMenosUsada(String texto) {
        if (texto == null || texto.isBlank()) return "";

        Map<String, Integer> frecuencia = contarFrecuenciaPalabras(texto);
        if (frecuencia.isEmpty()) return "";

        return Collections.min(frecuencia.entrySet(), Map.Entry.comparingByValue()).getKey();
    }

    @Override
    public String reemplazarPalabra(String texto, String palabraBuscada, String reemplazo) {
        if (texto == null || palabraBuscada == null || reemplazo == null) return texto;
        return texto.replaceAll("(?i)\\b" + palabraBuscada + "\\b", reemplazo);
    }

    //Aux
    private Map<String, Integer> contarFrecuenciaPalabras(String texto) {
        Map<String, Integer> frecuencia = new HashMap<>();
        String[] palabras = texto.toLowerCase().split("\\W+");

        for (String palabra : palabras) {
            if (palabra.isBlank()) continue;
            frecuencia.put(palabra, frecuencia.getOrDefault(palabra, 0) + 1);
        }
        return frecuencia;
    }
}
