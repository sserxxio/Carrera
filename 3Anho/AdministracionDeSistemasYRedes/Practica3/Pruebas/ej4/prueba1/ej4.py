#!/usr/bin/env python3
import argparse
import os

#Parseado de argumentos
parser = argparse.ArgumentParser(description='Deglosing of C script')
parser.add_argument('-i', '--input', type=str, help='Archivo de entrada .c')
parser.add_argument('-o', '--output', type=str, help='Archivo de salida de las funciones int e imports')
args = parser.parse_args()

#Verificamos los argumentos
if not args.input:
    print("Error: Hace falta un archivo de entrada")
    print("Ejemplo de uso: ./ej4.py -i input.c -o output.c")
    exit(1)

if not args.output:
    print("Error: Hace falta un archivo de salida")
    print("Ejemplo de uso: ./ej4.py -i input.c -o output.c")
    exit(1)

#Abrimos el archivo y leemos las lineas
try:
    inputFile = open(args.input, 'r')
    lines = inputFile.readlines()
except Exception as e:
    print("Error: El archivo de entrada no se pudo abrir")
    exit(1)

#Creamos los directorios para las float y las void
base_dir = os.path.dirname(args.output) or "."
voidFile = os.path.join(base_dir, "void")
floatFile = os.path.join(base_dir, "float")

os.makedirs(voidFile, exist_ok=True)
os.makedirs(floatFile, exist_ok=True)

outputFile = open(args.output, 'w')

currentlyFunc = False
checkFirstBracket = False
dontWrite = False

def startFunc():

    global dontWrite; global checkFirstBracket; global bracketCounter; global lineSplit
    global outputFile; global voidFile; global floatFile; global lineSplit; global currentlyFunc

    #Abrimos el archivo correspondiente
    currentlyFunc = True
    if lineSplit[0] == "void":
        outputFile.write(f"#include \"void/{lineSplit[1].split("(")[0]}.c\"\n")
        if os.path.exists(f"{voidFile}/{lineSplit[1].split("(")[0]}.c"):
            dontWrite = True
        outputFile.close()
        outputFile = open(f"{voidFile}/{lineSplit[1].split("(")[0]}.c", 'a')

    if lineSplit[0] == "float":
        outputFile.write(f"#include \"float/{lineSplit[1].split("(")[0]}.c\"\n")
        if os.path.exists(f"{floatFile}/{lineSplit[1].split("(")[0]}.c"):
            dontWrite = True
        outputFile.close()
        outputFile = open(f"{floatFile}/{lineSplit[1].split("(")[0]}.c", 'a')

    checkFirstBracket = False
    bracketCounter = 0

def checkFunc():
    
    global currentlyFunc; global dontWrite; global checkFirstBracket
    global bracketCounter; global lineSplit; global outputFile

    #Vemos cuantos brackets se abren y se cierran por linea
    for part in lineSplit:
        if "{" in part:
            bracketCounter += 1
            checkFirstBracket = True

        if "}" in part:
            bracketCounter -= 1
    
    if dontWrite == False:
        outputFile.write(line)

    #Checkeamos si hemos pasado por el primer bracket y si se han cerrado todos
    if checkFirstBracket and bracketCounter == 0:
        checkFirstBracket = False
        currentlyFunc = False
        outputFile.close()
        outputFile = open(args.output, 'a')
        dontWrite = False

for i in range(len(lines)):

    line = lines[i]
    lineSplit = line.split()

    #Si la linea no es vacia hacemos comprobaciones, si lo es, escribimos un salto y vamos a la siguiente
    if lineSplit:

        #Si nos encontramos una void o float
        if lineSplit[0] == "void" or lineSplit[0] == "float":
            #Abrimos el archivo correspondiente
            startFunc()
        #Si estamos en medio de una void o float
        if currentlyFunc:
            checkFunc()
        else:
            if dontWrite == False:
                outputFile.write(line)
    else:
        if dontWrite == False:
            outputFile.write("\n")

outputFile.close()
inputFile.close()