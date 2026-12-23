# Especificaciones del sistema

Ubuntu 24.04.4 LTS

gcc 13.3.0

flex 2.6.4

# Compilacion y ejecucion

Para compilar, solo hay que ejecutar el script 'make.sh' en la misma carpeta donde esten todos los archivos '.c', '.h' y '.l'.

Esto creara y dara permisos de ejecucion al archivo 'main', que solo hay que ejecutar en al misma carpeta que 'regression.d'.

No hay que introducir 'regression.d' por linea de comandos por comodidad, ya esta 'hardcodeado'.

# Output

El programa escribirá por pantalla todos los componentes lexicos que encuentre. Antes de comenzar y despues de acabar, imprime la tabla de simbolos entera

Si este componente es solo 1 caracter, este devolvera su codigo ascii.

Si es un identificador, lo introducira en la tabla de simbolos y devolvera su token.

Si es una palabra reservada o un simbolo de mas de 1 caracter, devolvera su token, que se introduce al principio del programa.