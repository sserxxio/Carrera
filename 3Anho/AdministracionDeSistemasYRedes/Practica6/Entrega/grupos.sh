#!/bin/bash

# Lista de departamentos
departamentos=("gerencia" "administracion" "programacion" "sistemas" "comercial" "rrhh" "contabilidad")

echo "Creando grupos de departamentos..."
for dep in "${departamentos[@]}"; do
    if ! getent group "$dep" > /dev/null; then
        groupadd "$dep"
        echo "Grupo creado: $dep"
    else
        echo "Grupo ya existe: $dep"
    fi
done

echo "Creando grupos jefes y empleados..."
for je in jefes empleados; do
    if ! getent group "$je" > /dev/null; then
        groupadd "$je"
        echo "Grupo creado: $je"
    else
        echo "Grupo ya existe: $je"
    fi
done
echo "Se han creado todos los grupos"

echo "Creando directorios de departamentos..."
for dep in "${departamentos[@]}"; do
    dir="/home/$dep"
    workdir="$dir/work"

    #Directorio departamento
    mkdir -p "$dir"
    chown root:"$dep" "$dir"
    chmod 750 "$dir"

    #Directorio work
    mkdir -p "$workdir"
    chown root:"$dep" "$workdir"
    chmod 770 "$workdir"
done
echo "Se han creado todos los directorios de departamento"

echo "Creando directorios comunes..."
mkdir -p /home/comun
chown root:root /home/comun
#Permisos: 1777 (rwxrwxrwt)
chmod 1777 /home/comun

mkdir -p /home/comun/comunJefes
chown root:jefes /home/comun/comunJefes
#Permisos: 1770 (rwxrwx--T)
chmod 1770 /home/comun/comunJefes

echo "Se han creado todos los directorios comunes"
