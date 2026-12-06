#include "comun.hpp"
#include <random>
#include <set>

vector<size_t> identificadores;

int main(int argc, char** argv) {
    // modo individual: ./prog <dataset> consulta <id> <k>
    bool individual = argc >= 3 && string(argv[2]) == "consulta";

    datos_t base = leer(argv[1]);
    size_t punto_consulta = 0;
    size_t k = 0;

    if (individual) {
        punto_consulta = leer_entero(argv[3]);
        k = leer_entero(argv[4]);
    }

    datos_t consultas;
    vector<vector<vecino_t>> referencia;
    string nombre = argv[argc - 1];
    string destino;

    if (!individual) {
        string exe = argv[0];
        size_t sep = exe.find_last_of("/\\");
        string carpeta = ".";
        if (sep != string::npos)
            carpeta = exe.substr(0, sep);

        destino = carpeta_resultados(carpeta) + "/" + nombre + "_hnsw";
        if (argc == 4)
            destino = argv[2];

        // se eligen 50 puntos al azar de la base, sin repetir ni duplicados
        mt19937 gen(20261204);
        set<size_t> usados;
        consultas.cantidad = 50;
        consultas.dimensiones = base.dimensiones;

        while (identificadores.size() < 50) {
            size_t pos = gen() % base.cantidad;

            bool duplicado = false;
            for (auto anterior : identificadores)
                if (equal(base.fila(pos), base.fila(pos) + base.dimensiones, base.fila(anterior)))
                    duplicado = true;

            if (duplicado || !usados.insert(pos).second)
                continue;

            identificadores.push_back(pos);
            consultas.valores.insert(consultas.valores.end(), base.fila(pos), base.fila(pos) + base.dimensiones);
        }

        ofstream ids(destino + "_consultas.json");
        ids << "[";
        for (size_t i = 0; i < 50; ++i) {
            if (i)
                ids << ",";
            ids << identificadores[i];
        }
        ids << "]";
        ids.close();

        double t_ref = 0;
        referencia = calcular_referencia(base, consultas, destino + "_referencia.json", t_ref);
    }

    // construccion del indice HNSW
    auto t0 = reloj_t::now();
    index_dense_t indice =
        index_dense_t::make(metric_punned_t(base.dimensiones, metric_kind_t::l2sq_k, scalar_kind_t::f32_k));
    indice.reserve(index_limits_t(base.cantidad, 1));

    for (size_t p = 0; p < base.cantidad; ++p) {
        indice.add(p, base.fila(p));
        if ((p + 1) % 100000 == 0)
            cout << "Insertados " << p + 1 << endl;
    }
    double t_indice = segundos(t0);

    if (individual) {
        cout << "Tiempo de indizado: " << t_indice << " s\n";
        indice.change_expansion_search(max(size_t(256), k + 1));
        consultar_punto(indice, base, punto_consulta, k);
        return 0;
    }


    cout << "Indizado: " << t_indice << endl;
    ofstream salida(destino + "_resultado.json");
    salida << setprecision(12) << "{\"dataset\":\"" << nombre << "\",\"n\":" << base.cantidad
           << ",\"d\":" << base.dimensiones << ",\"indizado_s\":" << t_indice
           << ",\"memoria_estimada_bytes\":" << indice.memory_usage() << ",\"M\":" << indice.connectivity()
           << ",\"ef_construccion\":" << indice.expansion_add() << ",\"medidas\":[";

    size_t ef[] = {64, 256};
    for (size_t i = 0; i < 2; ++i) {
        indice.change_expansion_search(ef[i]);
        auto m = evaluar(indice, consultas, referencia, 0, 0, destino + "_detalle_" + to_string(ef[i]) + ".json", "HNSW ef=" + to_string(ef[i]));

        if (i)
            salida << ",";
        salida << "{\"ef_busqueda\":" << ef[i] << ",\"evaluacion\":";
        escribir_medida(salida, m);
        imprimir_tabla("USearch + HNSW (ef=" + to_string(ef[i]) + ")", nombre, base, t_indice, m);
        salida << "}";
    }
    salida << "]}";
    return 0;
}