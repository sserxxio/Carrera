El sistema inteligente desarrollado permite realizar consultas sobre las entidades deportivas, concellos e instalaciones de la comarca de Santiago.

**CONTENIDO:**
1. *03-12-2026_listado_de_entidades_deportivas.csv*: csv del que se toman los datos
2. *codigo_completo.ipynb*: notebook de python con el código ordenado
3. *grafo.ttl*: grafo en formato turtle con todos los datos
4. *templates.clp*: archivo con los templates para CLIPS
5. *BH.clp*: base de hechos
6. *reglas.clp*: archivo con las reglas
7. *reglas_python.clp*: archivo sin la primera regla

**EJECUCIÓN:**\
Si se desea ejecutar el sistema con la interfaz gráfica únicamente se tienen que ejeuctar la primera y última celda del notebook (descarga de librerías y la propia interfaz, respectivamente). Si se desea, también se pueden ir ejecutando todas las celdas del notebook en orden para ver cómo se construye el sistema paso a paso.

Si lo que se quiere es ejecutar el sistema desde CLIPS se deben importar los archivos *templates.clp*, *BH.clp* y *reglas.clp* en ese orden, y luego hacer un *reset*.

