#!/usr/bin/env python3
import argparse

def KMeans(data, K):

    center = [data[i] for i in range(K)]

    while 1:
        
        centerOld = center[:]
        tags = [0] * len(data)

        for i in range(len(data)):
            distMin = float("inf")
            jMin = -1
            for j in range(len(center)):
                dist = abs(data[i] - center[j])

                if dist < distMin:
                    distMin = dist
                    jMin = j
            tags[i] = jMin + 1
        
        center = [0.0] * K
        distances = [0.0] * K

        for i in range(len(data)):
            j = tags[i] - 1
            center[j] += data[i]
            distances[j] += 1
        
        for j in range(K):
            if distances[j] > 0:
                center[j] /= distances[j]

        if center == centerOld:
            break

    return (tags, center)

#Parseado de argumentos
parser = argparse.ArgumentParser(description='K-means')
parser.add_argument('-f', '--file', type=str, help='Archivo a abrir')
parser.add_argument('-k', '--K', type=int, help='Valor de K')
args = parser.parse_args()

#Abrimos el archivo y leemos las lineas
file = open(args.file, 'r')
lines = file.readlines()
K = args.K
data = tuple(int(i) for i in lines)

#Ejecutamos la funcion
(tags,center) = KMeans(data,K)

for i in range(len(data)):
    print(f"{data[i]} \t {tags[i]}")
