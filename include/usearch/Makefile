CXX = g++
CXXFLAGS = -std=c++11 -O3 -DNDEBUG
CPPFLAGS = -DUSEARCH_USE_NUMKONG=0

EJECUTABLE = evaluar_taco.exe
FUENTE = ../../cpp/main_taco.cpp
COMUN = ../../cpp/comun.hpp
CABECERAS_HNSW = $(wildcard ../../tmp/hnsw_original/usearch/*.hpp)
CABECERAS = index.hpp index_dense.hpp index_plugins.hpp motor_taco.hpp $(wildcard taco/*.hpp)

.PHONY: all compilar taco hnsw sift gist sift_hnsw gist_hnsw

all: compilar

compilar: taco hnsw

taco: $(EJECUTABLE)

hnsw: evaluar_hnsw.exe

$(EJECUTABLE): $(FUENTE) $(COMUN) $(CABECERAS) Makefile
	$(CXX) $(CPPFLAGS) -I.. $(CXXFLAGS) $(FUENTE) -o $(EJECUTABLE)

evaluar_hnsw.exe: ../../cpp/main_hnsw.cpp $(COMUN) $(CABECERAS_HNSW) Makefile
	$(CXX) $(CPPFLAGS) -I../../tmp/hnsw_original $(CXXFLAGS) ../../cpp/main_hnsw.cpp -o evaluar_hnsw.exe

sift: $(EJECUTABLE)
	./$(EJECUTABLE) ../../datos/sift_1m/sift_base_1m.fbin sift

gist: $(EJECUTABLE)
	./$(EJECUTABLE) ../../datos/gist_100000/gist_base_100000.fbin gist

sift_hnsw: evaluar_hnsw.exe
	./evaluar_hnsw.exe ../../datos/sift_1m/sift_base_1m.fbin sift

gist_hnsw: evaluar_hnsw.exe
	./evaluar_hnsw.exe ../../datos/gist_100000/gist_base_100000.fbin gist

