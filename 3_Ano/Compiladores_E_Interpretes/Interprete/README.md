# Especificaciones del sistema

Ubuntu 24.04.4 LTS

gcc 13.3.0

flex 2.6.4

bison 3.8.2

# Compilacion y ejecucion

Para compilar, solo hay que ejecutar el script 'make.sh' en la misma carpeta donde esten todos los archivos '.c', '.h', '.l' y '.y'.

Esto creara y dara permisos de ejecucion al archivo 'main', que solo hay que ejecutar en al misma carpeta que 'regression.d'.

Con el comando 'help()' se muestran todas las opciones de comandos propios.

Se puede ejecutar como './main prueba.ss' para probar el cargado de archivos por linea de comandos.

# Output

El programa dejara introducir por consola lineas para evaluar, y luego escribe el resultado de las operaciones.

Puede cargar archivos y escribira por pantalla el resultado de todas las operaciones que haga dentro de uno