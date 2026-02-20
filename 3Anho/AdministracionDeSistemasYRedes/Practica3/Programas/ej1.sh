#!/bin/sh

#Comprobamos que se nos pasaron 2 argumentos exactamente
if [ "$#" -ne 1 ]; then
    echo "Error: Se requieren 1 fichero."
    echo "Ejemplo:"
    echo "./ej1.sh fichero1"
    exit 1
fi

sed -E 's/^([0-9]+)([0-9])[0-9]{8}$/\1,\2 G/' "$1" \
| sed -E 's/^([0-9]+)([0-9])[0-9]{5}$/\1,\2 M/' \
| sed -E 's/^([0-9]+)([0-9])[0-9]{2}$/\1,\2 k/'
