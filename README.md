# USearch con TaCo y HNSW

Proyecto de EDA que integra un motor TaCo en C++ con USearch y lo compara con HNSW original. El código original de USearch conserva su licencia y atribución en `LICENSE` y `README_USearch_original.md`.

## Descargar

```cmd
git clone --recurse-submodules https://github.com/GinoSebastianD/ProyectoEDAUltimo.git
cd ProyectoEDAUltimo
```

## Compilar en Windows (CMD)

Instala MinGW/TDM-GCC con `g++` y `mingw32-make` disponibles en PATH. Desde la raíz del proyecto:

```cmd
cd include\usearch
mingw32-make
```

Para compilar por separado: `mingw32-make taco` o `mingw32-make hnsw`. Para recompilar todo: `mingw32-make -B`.

## Ejecutar las consultas

Desde `include\usearch`:

```cmd
mingw32-make sift
mingw32-make gist
mingw32-make sift_hnsw
mingw32-make gist_hnsw
```

Cada ejecución construye el índice y evalúa 50 consultas distintas del dataset, con 50 vecinos por consulta y excluyendo el propio punto. La consola muestra el progreso, las métricas por consulta y la tabla final. Los JSON se guardan en `include/usearch/resultados`. HNSW evalúa expansiones 64 y 256.

Los datasets no se incluyen en el repositorio. Antes de ejecutar las consultas, coloca los archivos `.fbin` en estas rutas: `datos/sift_1m/sift_base_1m.fbin` (1 millón de puntos, 128 dimensiones) y `datos/gist_100000/gist_base_100000.fbin` (100 mil puntos, 960 dimensiones).

## Prueba con puntos generados

Desde `include\usearch`:

```cmd
g++ -std=c++11 -O2 -DUSEARCH_USE_NUMKONG=0 -I.. ../../cpp/prueba_taco.cpp -o prueba_taco.exe
prueba_taco.exe
```

## Ubicación del código

- `include/usearch/motor_taco.hpp`: clase principal del motor TaCo.
- `include/usearch/taco/`: módulos de construcción, transformación, agrupamiento, índice invertido y colisiones.
- `cpp/main_taco.cpp`: programa principal para evaluar USearch + TaCo.
- `cpp/main_hnsw.cpp`: programa principal para evaluar USearch + HNSW.
- `cpp/comun.hpp`: lectura de datos, referencia exacta y métricas compartidas.
- `tmp/hnsw_original/usearch/`: encabezados originales de HNSW necesarios para la comparación.
