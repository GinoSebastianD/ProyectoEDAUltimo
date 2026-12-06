# TaCo con SIFT-1M: 50 consultas

Dataset completo de ANN-Benchmarks: 1 000 000 de vectores de 128 dimensiones. El archivo publicado en https://ann-benchmarks.com/sift-128-euclidean.hdf5 y enlazado por https://github.com/erikbern/ann-benchmarks se obtuvo inicialmente del espejo https://huggingface.co/datasets/hhy3/ann-datasets (primeros 50331648 bytes) y se completo desde el servidor oficial con curl. Se verifico que el SHA-256 completo coincide con el publicado por el espejo. La procedencia se conserva en datos/sift_1m/procedencia.json.

Se eligieron 50 consultas diferentes de las 10 000 oficiales, con semilla 20261125. Los índices originales se conservan en datos/sift_1m/procedencia.json. No se ajustaron parámetros con estas consultas.

## Resultados

- Recall@1: 100.00 %.
- Recall@10: 100.00 %.
- Recall@50 estricto por identificadores: **99.88 %**, 2497 de 2500 vecinos correctos.
- Recall@50 aceptando empates de distancia en el límite oficial: 100.00 %.
- Peor recall@50 individual: 98.00 %.
- Latencia media: 80.243 ms por consulta.
- Latencia p95: 102.284 ms.
- Tiempo acumulado de las 50 búsquedas: 4.012 s.
- Rendimiento secuencial: 12.46 consultas por segundo.
- Promedio de distancias completas: 330935.30, equivalente al 33.09 % de la base por consulta.
- Inserción: 0.509 s.
- Entrenamiento: 54.001 s, incluyendo transformación e índices.
- Referencia exhaustiva para las 50 consultas: 5.637 s.
- Memoria estimada del índice: 698.20 MiB; no representa el pico de memoria del proceso.

## Configuración y verificación

Se utilizaron 6 subespacios de 6 dimensiones, 32 centroides por mitad y 20 iteraciones. Alfa=0.5 y beta=0.4 se fijaron antes de ejecutar las consultas, reutilizando el ajuste conservador de búsqueda de la prueba anterior de GIST. No se cambió el motor ni sus valores predeterminados.

Cada búsqueda devuelve 50 resultados. Recall@1 y recall@10 se calculan con los prefijos respectivos. La referencia se recalculó mediante distancia euclídea al cuadrado sobre el millón completo, acumulando en double y desempatando por identificador. Se contrastaron los umbrales de los 50 vecinos con el ground truth oficial. Las diferencias de identificadores en empates pueden reducir el recall estricto sin empeorar la distancia.

Las consultas no forman parte del entrenamiento del índice. Coincidencias exactas de distancia cero consulta/base: 0. El recall corresponde a estas 50 consultas; no es una evaluación de las 10 000 consultas oficiales.

Los tiempos proceden de una sola ejecución local y secuencial, sin incluir descarga ni conversión. No son comparables directamente con las cifras de ANN-Benchmarks en otro hardware. Las distancias completas contabilizadas excluyen proyección y búsqueda de centroides.

## Archivos

- resultado.json: métricas agregadas.
- detalle_consultas.json: los 50 vecinos devueltos, distancias, recall y latencia de cada consulta.
- referencia_exacta.json: vecinos exactos recalculados.
- validacion.json: comparación con la referencia oficial.
- entorno.json: compilador, equipo y hashes del código.

Para repetir desde la raíz del repositorio:

~~~powershell
g++ -std=c++11 -O3 -DNDEBUG -Iinclude cpp/evaluar_sift_taco.cpp -o build_example/evaluar_sift_taco.exe
.\build_example\evaluar_sift_taco.exe
~~~
