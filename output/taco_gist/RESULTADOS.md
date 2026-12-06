# Resultados TaCo con GIST-100k

Se evaluo el motor C++ del proyecto con **100 000 vectores reales de 960 dimensiones**, provenientes de GIST1M, uno de los datasets del paper. Se seleccionaron las primeras 100 000 filas del espejo, no una muestra aleatoria del millon.

## Resultado final en 100 consultas reservadas

- Recall@1: **100.00 %**.
- Recall@10: **99.80 %**.
- Recall@50: **99.70 %**: 4985 vecinos correctos de 5000 esperados.
- Menor recall@50 de una consulta: 96.00 %.
- Consultas con recall@50 de 100 %: 89 de 100.
- Intervalo bootstrap del 95 % para el promedio recall@50: 99.52 % a 99.86 %. Se remuestrean consultas, no vecinos individuales.
- Latencia media: 38.844 ms por consulta; percentil 95: 42.596 ms.
- Rendimiento secuencial observado: 25.74 consultas por segundo.
- Distancias completas: 33157.3 por consulta, el 33.16 % de la base. Esto excluye las distancias a centroides y la proyeccion.
- Insercion: 0.220 s.
- Entrenamiento completo: 123.211 s, incluyendo la transformacion.
- Memoria estimada del indice: 517.72 MiB; no es el pico total del proceso.

## Configuracion elegida

4 subespacios de 10 dimensiones, 32 centroides por mitad, 20 iteraciones, proporcion de colisiones alfa=0.5, proporcion de candidatos beta=0.4. La proyeccion conserva 40 dimensiones para contar colisiones; la distancia final usa las 960 dimensiones originales.

Se compararon 16 configuraciones usando las primeras 100 consultas oficiales. La regla de seleccion, fijada de antemano, fue superar 99.5 % en recall@10 y recall@50 con el menor promedio de distancias completas. Despues se abrieron las consultas 100 a 199 para medir el resultado final, sin ajustar los parametros con ellas.

Los valores altos de alfa y beta amplian el trabajo para mejorar el recall y pueden superar los intervalos explorados en el paper. Este resultado no demuestra que TaCo sea mas rapido que HNSW, ni reproduce las pruebas del millon de vectores o del servidor del articulo.

## Verificacion

Se calculo una referencia exacta independiente recorriendo los 100 000 vectores por consulta, con distancia euclidea al cuadrado acumulada en double. Se comprobaron adicionalmente cinco referencias completas con NumPy y se recalculo el recall desde los identificadores guardados. Se verificaron los hashes de los archivos. Coincidencias de distancia cero entre consultas de prueba y base: 0.

Las medidas de latencia proceden de una ejecucion secuencial local con GCC 10.3.0, optimizacion O3 y sin fast-math. Los detalles del equipo y las huellas del codigo estan en entorno.json. Las consultas devuelven 50 resultados; recall@10 y recall@1 se calculan sobre los prefijos de esos resultados.

## Archivos entregados

- datos/gist_100000/gist_base_100000.fbin: dataset solicitado.
- datos/gist_100000/LEEME.md: formato y lectura.
- calibracion.json: resultados de las 16 configuraciones en ajuste.
- resultado.json: resumen de la evaluacion final.
- detalle_prueba.json: vecinos, distancias, recall y latencia de cada consulta.
- referencia_prueba.json: los 50 vecinos exactos de cada consulta.
- validacion.json: comprobaciones independientes e intervalo bootstrap.
- recall_gist.png: grafico de recall y trabajo.
- GIST-100k.zip: dataset, consultas, procedencia y resultados juntos.

Para reproducir, ejecutar cpp/ejecutar_gist_taco.ps1 desde PowerShell. El programa C++ de evaluacion es cpp/evaluar_gist_taco.cpp. La descarga y el benchmark utilizan datos publicados, sin copiar codigo de motores externos.

Origen original: http://corpus-texmex.irisa.fr/

Espejo: https://huggingface.co/datasets/maknee/gist1m
