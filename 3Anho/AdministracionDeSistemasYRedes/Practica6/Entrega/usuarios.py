#!/usr/bin/env python3

import argparse
import subprocess
import pwd
import grp
import os
import random
import string
from passlib.hash import md5_crypt

#Función para generar una contraseña aleatoria
def generar_contra(longitud=8):
    caracteres = string.ascii_letters + string.digits
    return ''.join(random.choice(caracteres) for _ in range(longitud))

def main():

    #Leemos los argumentos
    parser = argparse.ArgumentParser(description="Crea usuarios")

    parser.add_argument("-u", "--usuario", type=str, required=True,
                        help="Nombre del usuario (obligatorio)")

    parser.add_argument("-d", "--departamento", type=str, required=True,
                        help="Departamento del usuario (obligatorio)")

    #Argumentos para jefe o empleado
    #Uno no puede ser ambos a la vez
    rolArg = parser.add_mutually_exclusive_group()
    rolArg.add_argument("-j", "--jefe", action="store_true",
                     help="Indica que es jefe")
    rolArg.add_argument("-e", "--empleado", action="store_true",
                     help="Indica que es empleado")
    parser.add_argument("-p", "--password", type=str,
                        help="Contraseña, si no se introduce se generara una aleatoria")

    args = parser.parse_args()

    #Pasamos los argumentos a variables
    usuario = args.usuario
    dep = args.departamento
    contra = args.password
    es_jefe = args.jefe
    es_empleado = args.empleado

    ##Comprobaciones

    #Si no especifica rol, por defecto es empleado
    if not es_jefe and not es_empleado:
        es_empleado = True
    
    #Comprobamos si ya existe un usuario con el nombre proporcionado
    try:
        pwd.getpwnam(usuario)
        print(f"ERROR: El usuario '{usuario}' ya existe.")
        exit(1)
    except KeyError:
        pass 

    #Comprobamos si existe ya grupo con el nombre proporcionado
    try:
        grp.getgrnam(dep)
    except KeyError:
        print(f"ERROR: El departamento '{dep}' no existe como grupo.")
        exit(1)

    #Comprobamos que exista el grupo de jefe/empleados
    rol = "jefes" if es_jefe else "empleados"
    try:
        grp.getgrnam(rol)
    except KeyError:
        print(f"ERROR: El grupo '{rol}' no existe.")
        exit(1)

    #Si no hay contraseña
    if contra is None:
        contra = generar_contra()

    contra_cifrada = md5_crypt.hash(contra)

    ##Ejecucion

    #Creamos el comando para añadir el usuario con los datos dados
    dir = f"/home/{dep}/{usuario}"
    cmd = [
        "useradd", usuario,
        "-m",
        "-d", dir,
        "-g", dep,
        "-G", rol,
        "-p", contra_cifrada,
        "-s", "/bin/bash",
        "-c", f"{usuario},{dep}"
    ]

    #Intentamos ejecutar el comando que acabamos de crear
    try:
        subprocess.run(cmd, check=True)
    except subprocess.CalledProcessError:
        print("ERROR: useradd falló.")
        exit(1)

    #Anunciamos que se ha creado el usuario correctamente
    print("\nUsuario creado satisfactoriamente")
    print(f"user:\t{usuario}")
    print(f"dep:\t{dep}")
    print(f"clave:\t{contra}")
    print(f"home:\t{dir}")
    print(f"gecko:\t{usuario},{dep}")
    print(f"grupo:\t{'jefes' if es_jefe else 'empleados'}")

    #Ponemos las condiciones de la contraseña y lo anunciamos
    try:
        subprocess.run(["chage", "-M", "30", "-W", "10", usuario])
    except subprocess.CalledProcessError:
        print("ERROR: chage falló.")
        exit(1)
    print("opciones de la contrasena puestas correctamente");

    #Creamos los enlaces simbolicos
    try:
        #/home/dep/user/work a /home/dep/work
        work_dep = f"/home/{dep}/work"
        link_work = f"{dir}/work"
        if not os.path.exists(link_work):
            subprocess.run(["ln", "-s", work_dep, link_work])
        print(f"creado {work_dep}")

        #/home/dep/user/comun a /home/comun
        link_comun = f"{dir}/comun"
        if not os.path.exists(link_comun):
            subprocess.run(["ln", "-s", "/home/comun", link_comun])
        print(f"creado /home/comun")

        #Si es jefe, /home/dep/user/comunJefes a /home/comun/comunJefes
        if es_jefe:
            link_cj = f"{dir}/comunJefes"
            if not os.path.exists(link_cj):
                subprocess.run(["ln", "-s", "/home/comun/comunJefes", link_cj])    
            print(f"creado /home/comun/comunJefes\n")

    except subprocess.CalledProcessError:
        print("ERROR: ln falló.")
        exit(1)
    

if __name__ == "__main__":
    main()
