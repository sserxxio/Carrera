Analizador Lexico - Subconjunto de D

ENTORNO
 
    SO          Ubuntu 22.04.3 LTS (WSL2, kernel 6.6.87.2-microsoft-standard)
    GCC         11.4.0
    Make        4.3
    Valgrind    3.18.1

COMPILACION

    make


EJECUCION

    ./main regression.d


SALIDA

    Cada componente lexico reconocido se imprime en el formato:

        <token, lexema>

    Ejemplo:

        <300, import>
        <320, std>
        <46, .>
        <320, stdio>
        <59, ;>


TOKENS

    300-307   Palabras reservadas: import, double, int, void, return, while, foreach, cast
    320       Identificador
    330       Literal numerico (decimal, binario 0b, fraccionario, exponencial)
    331       Literal string
    350       +=
    351       ==
    352       ++
    400       EOF
    ASCII     Simbolos de un caracter (; -> 59, ( -> 40, etc.)


FICHEROS

    main.c              Punto de entrada
    lexico.c / .h       Automatas de reconocimiento
    entrada.c / .h      Sistema de doble buffer con centinelas
    ts.c / .h           Tabla de simbolos hash (hash djb2)
    errores.c / .h      Gestion centralizada de errores
    definiciones.h      Constantes y tipo Token
    sintactico.c / .h   Realiza el analisis sintactico


CARACTERISTICAS

    - Automatas modulares para identificadores, numeros, strings, comentarios y simbolos
    - Tabla de simbolos hash
    - Sistema de entrada con doble buffer y deteccion de desbordamiento recuperable
    - Tres tipos de comentario: // linea, /* bloque */ y /+ anidado +/
    - Literales numericos con prefijo binario 0b, separador _, parte fraccionaria y exponente
    - Secuencias de escape en strings (\", \\, etc.)
    - Gestion centralizada de errores en errores.c
    - Liberacion completa de memoria verificada con Valgrind
    - Compila sin warnings con -Wall

