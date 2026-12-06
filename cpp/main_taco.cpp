#include "comun.hpp"
#include <random>
#include <set>
#include "iostream"
using namespace std;
vector<size_t> identificadores;

int main(int cantidad_argumentos, char** argumentos) {
        
        datos_t base = leer(argumentos[1]);
        string nombre = argumentos[cantidad_argumentos - 1];
        string ejecutable = argumentos[0];
        size_t separador = ejecutable.find_last_of("/\\");
        string carpeta = ".";

        if (separador != string::npos) {

            carpeta = ejecutable.substr(0, separador);
        }

        string destino = carpeta_resultados(carpeta) + "/" + nombre;
        destino += "_taco";

        if (cantidad_argumentos == 4)
            destino = argumentos[2];

        mt19937 generador(20261204);
        set<size_t> usados;
        datos_t consultas;
        consultas.cantidad = 50;

        consultas.dimensiones = base.dimensiones;
        while(identificadores.size()<50) {

            size_t posicion = generador() % base.cantidad;
            bool duplicado = false;
            for (auto anterior : identificadores)
                if (equal(base.fila(posicion), base.fila(posicion) + base.dimensiones, base.fila(anterior)))
                    duplicado = true;
            if (duplicado || !usados.insert(posicion).second)
                continue;
            identificadores.push_back(posicion);
            consultas.valores.insert(consultas.valores.end(), base.fila(posicion),
                                     base.fila(posicion) + base.dimensiones);
        }

        ofstream ids((destino + "_consultas.json").c_str());
        ids << "[";
        for (size_t i = 0; i < 50; ++i) {
            if (i)
                ids << ",";
            ids << identificadores[i];
        }

        ids << "]";
        ids.close();
        double tiempo_referencia = 0;
        auto referencia = calcular_referencia(base, consultas, destino + "_referencia.json", tiempo_referencia);
        auto inicio = reloj_t::now();
        index_dense_t indice = index_dense_t::make(metric_punned_t(base.dimensiones, metric_kind_t::l2sq_k, scalar_kind_t::f32_k));
        indice.reserve(index_limits_t(base.cantidad, 1));
        configuracion_taco_t configuracion;
        configuracion.subespacios = base.dimensiones == 128 ? 6 : 4;
        configuracion.dimensiones_subespacio = base.dimensiones == 128 ? 6 : 10;
        configuracion.centroides_por_mitad = 32;
        configuracion.iteraciones = 20;
        configuracion.proporcion_colisiones = 0.5;
        configuracion.proporcion_candidatos = 0.4;
        indice.configurar_taco(configuracion);


        
        for(std::size_t punto=0;punto<base.cantidad;++punto) {
            if (!indice.add(punto, base.fila(punto))) {

                throw runtime_error("Insercion fallida");
            }
            if ((punto + 1) % 100000 == 0)
                cout << "Insertados " << punto + 1 << endl;

        }
        cout << "Entrenando" << endl;
        indice.entrenar_taco();
      
        double indizado = segundos(inicio);
        cout << "Indizado: " << indizado << endl;
        ofstream salida((destino + "_resultado.json").c_str());
        salida << setprecision(12) << "{\"dataset\":\"" << nombre << "\",\"n\":" << base.cantidad
               << ",\"d\":" << base.dimensiones << ",\"indizado_s\":" << indizado
               << ",\"memoria_estimada_bytes\":" << indice.memory_usage() << ",\"M\":" << indice.connectivity()
               << ",\"ef_construccion\":" << indice.expansion_add() << ",\"medidas\":[";
        auto medida = evaluar(indice, consultas, referencia, 0.5, 0.4, destino + "_detalle.json");
        escribir_medida(salida, medida);
        imprimir_tabla("USearch + TACO", nombre, base, indizado, medida);
        salida << "]}";
        return 0;
}

