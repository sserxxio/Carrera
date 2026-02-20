#!/bin/sh

#Comprobamos que se nos pasaron 2 argumentos exactamente
if [ "$#" -ne 2 ]; then
    echo "Error: Se requieren exactamente 2 ficheros."
    echo "Ejemplo:"
    echo "./ej2.sh fichero1 fichero2"
    exit 1
fi

#Comprobamos que los ficheros dados existen y que tienen los permisos de lectura necesarios
if [ ! -f "$1" ]; then
    echo "Error: '$1' no es un fichero valido, ambos ficheros tienen que existir"
    echo "Ejemplo:"
    echo "./ej2.sh fichero1 fichero2"
    exit 1
fi
if [ ! -r "$1" ]; then
    echo "Error: No tienes permisos de lectura en '$1', ambos ficheros tienen que tener permisos de lectura."
    echo "Ejemplo:"
    echo "./ej2.sh fichero1 fichero2"
    exit 1
fi

if [ ! -f "$2" ]; then
    echo "Error: '$2' no es un fichero valido, ambos ficheros tienen que existir"
    echo "Ejemplo:"
    echo "./ej2.sh fichero1 fichero2"
    exit 1
fi
if [ ! -r "$2" ]; then
    echo "Error: No tienes permisos de lectura en '$2', ambos ficheros tienen que tener permisos de lectura."
    echo "Ejemplo:"
    echo "./ej2.sh fichero1 fichero2"
    exit 1
fi

paste -d '$' $1 $2 | awk -F '$' '{ 
  if ($1 != $2) 
    print "* Las lineas "NR " difieren\n<- " $1 "\n-> " $2 ""; 
}'
