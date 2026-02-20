using System;
using System.Collections;
using System.Collections.Generic;
using System.IO;
using System.Linq;

class Program
{
    public static void Main()
    {
        Console.WriteLine("Introduzca camino a la tabla: ");
        string path = Console.ReadLine();
        string[] lines = File.ReadAllLines(path);

        //Leemos los estados, estados finales y acciones posibles
        string[] states = lines[0].Split(" ", StringSplitOptions.RemoveEmptyEntries).Skip(1).ToArray();
        string[] success = lines[1].Split(" ", StringSplitOptions.RemoveEmptyEntries).Skip(1).ToArray();
        string[] actions = lines[2].Split(" ", StringSplitOptions.RemoveEmptyEntries).Skip(1).ToArray();

        //Leemos la tabla de transiciones
        string[][][] tabla = lines.Skip(4)
            .Select(linea => linea.Split('#')
                .Select(celda => celda.Trim().Split(' ', StringSplitOptions.RemoveEmptyEntries))
                .ToArray())
            .ToArray();


        ArrayList input = new ArrayList();
        Console.WriteLine("Desea introducir los caracteres uno a uno o con una cadena?");
        Console.WriteLine("Uno a uno (1)");
        Console.WriteLine("Todos (2)");

        int option = int.Parse(Console.ReadLine());
        if (option == 1)
        {
            Console.Write("Introduzca la cadena a evaluar (Presione Enter despues de cada accion, introduzca \"\\\" para acabar): ");
            string val;
            while ((val = Console.ReadLine()) != "\\")
                input.Add(val);
        }
        else
        {
            Console.Write("Introduzca la cadena a evaluar (Presione Enter para terminar): ");
            string hardInput = Console.ReadLine();
            for (int i = 0; i < hardInput.Length; i++)
                input.Add(hardInput[i].ToString());
        }

        //Ponemos como indice de la cadena vacia el siguiente al ultimo de las acciones
        int epsilonIndex = actions.Length;

        //Empezamos en el cierre-E del estado inicial
        List<string> currentStates = EpsilonClosure(states[0], tabla, states, epsilonIndex);
        Console.WriteLine("Estado inicial: " + string.Join(", ", currentStates));

        //Comenzamos a iterar por la caedna de entrada
        for (int i = 0; i < input.Count; i++)
        {
            string symbol = input[i].ToString();

            HashSet<string> newStates = new();

            foreach (string state in currentStates)
            {
                int estadoIndex = Array.IndexOf(states, state);
                int accionIndex = Array.IndexOf(actions, symbol);
                if (estadoIndex == -1 || accionIndex == -1)
                    continue;

                string[] destinos = tabla[estadoIndex][accionIndex];
                foreach (string destino in destinos)
                {
                    if (string.IsNullOrEmpty(destino)) continue;

                    //Agregamos el cierre-E del destino
                    var cierre = EpsilonClosure(destino, tabla, states, epsilonIndex);
                    foreach (string c in cierre)
                        newStates.Add(c);

                    Console.WriteLine($"{state} --{symbol}--> {destino} (ε-cierre: {string.Join(",", cierre)})");
                }
            }

            currentStates = newStates.ToList();

            if (currentStates.Count == 0)
            {
                Console.WriteLine("No hay más transiciones posibles. Cadena fallida.");
                return;
            }

            Console.WriteLine("\nEstados actuales: " + string.Join(", ", currentStates));
        }

        Console.WriteLine("\nFin de cadena");
        Console.WriteLine("Estados finales alcanzados: " + string.Join(", ", currentStates));

        bool aceptada = currentStates.Any(s => success.Contains(s));
        Console.WriteLine(aceptada ? "\nCadena exitosa" : "\nCadena fallida");
    }

    //Cierre epsilon completo
    static List<string> EpsilonClosure(string estado, string[][][] tabla, string[] states, int epsilonIndex)
    {
        var closure = new HashSet<string> { estado };
        var pendientes = new Queue<string>();
        pendientes.Enqueue(estado);

        while (pendientes.Count > 0)
        {
            var actual = pendientes.Dequeue();
            int index = Array.IndexOf(states, actual);
            if (index == -1) continue;

            var epsilons = tabla[index][epsilonIndex];
            foreach (var e in epsilons)
            {
                if (!string.IsNullOrEmpty(e) && !closure.Contains(e))
                {
                    closure.Add(e);
                    pendientes.Enqueue(e);
                }
            }
        }

        return closure.ToList();
    }
}
