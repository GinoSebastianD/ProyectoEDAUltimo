# GIST-100k: 100 000 vectores reales de 960 dimensiones

Este subconjunto procede de GIST1M, uno de los datasets evaluados por el paper TaCo. El original tiene un millon de vectores; este experimento utiliza exactamente los primeros 100 000 del espejo indicado abajo. No es una muestra aleatoria del millon y sus resultados no deben presentarse como resultados sobre GIST1M completo.

Origen del dataset: http://corpus-texmex.irisa.fr/

Espejo de descarga: https://huggingface.co/datasets/maknee/gist1m

Revision fijada: a82497d163022c768ca9288b1d83f9cd0c97640b

Se descargaron datos, no implementaciones de algoritmos.

## Archivos

- gist_base_100000.fbin: base de 100 000 vectores por 960 dimensiones; 384 000 008 bytes.
- gist_consultas_1000.fbin: las 1000 consultas del conjunto publicado.
- consultas_ajuste_100.fbin: consultas oficiales 0 a 99, utilizadas para elegir parametros.
- consultas_prueba_100.fbin: consultas oficiales 100 a 199, reservadas para la evaluacion final.
- procedencia.json: seleccion, origen y hashes SHA-256 de los archivos entregados.

Los identificadores de los vectores son sus posiciones, desde 0 hasta 99 999. Las coordenadas se conservan en float32, sin normalizacion ni cuantizacion adicional.

## Formato y lectura

Todos los numeros se guardan en little endian. Los primeros ocho bytes son dos enteros sin signo de 32 bits: cantidad de vectores y numero de dimensiones. A continuacion vienen las coordenadas float32, fila por fila.

Lectura con Python y NumPy:

~~~python
import numpy as np

with open("gist_base_100000.fbin", "rb") as archivo:
    cantidad, dimensiones = np.fromfile(archivo, dtype="<u4", count=2)
    datos = np.fromfile(archivo, dtype="<f4").reshape(int(cantidad), int(dimensiones))

print(datos.shape)
print(datos[0])
~~~

El programa C++ cpp/evaluar_gist_taco.cpp incluye un lector con la biblioteca estandar y permite repetir la evaluacion.

## Protocolo

La distancia es euclidea al cuadrado. La referencia exacta se recalcula comparando cada consulta contra los 100 000 vectores, con acumulacion en double y desempate por identificador. No se usa el ground truth del millon, porque no corresponde a este subconjunto.

Se ajustan los parametros con 100 consultas y despues se fija la configuracion antes de abrir el archivo de las otras 100 consultas. Se devuelve k=50, como en el paper, y se mide recall@1, recall@10 y recall@50 sobre los prefijos correspondientes.

Se usan 4 subespacios de 10 dimensiones, conforme a la configuracion GIST de la tabla 3 del paper. El benchmark fija 32 centroides por mitad y 20 iteraciones. Las proporciones de colisiones y candidatos se exploran, incluyendo valores mayores que los intervalos publicados, para priorizar un recall alto. Los resultados no reproducen el hardware, volumen o tiempos del paper.

La seleccion en ajuste busca al menos 99.5 % tanto en recall@10 como en recall@50 y escoge el menor promedio de distancias completas entre las configuraciones que cumplen. El resultado de prueba se informa sin cambiar los parametros a partir de esas consultas.

Las cifras de latencia corresponden a una ejecucion local, secuencial, despues del entrenamiento, y pueden cambiar con la carga del equipo. El tiempo de entrenamiento incluye media, covarianza, descomposicion, proyeccion, K-means e indices invertidos.
