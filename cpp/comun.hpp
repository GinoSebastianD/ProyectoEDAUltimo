#pragma once

#include <cerrno>
#include <stdexcept>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#endif
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <string>
#include <usearch/index_dense.hpp>
#include <vector>

using namespace std;
using namespace unum::usearch;

typedef chrono::steady_clock reloj_t;

extern vector<size_t> identificadores;

struct datos_t {
    uint32_t cantidad = 0;
    uint32_t dimensiones = 0;
    vector<float> valores;

    const float* fila(size_t i) const { return valores.data() + i * dimensiones; }
};

struct vecino_t {
    double distancia;
    size_t clave;

    bool operator<(const vecino_t& o) const {
        if (distancia == o.distancia)
            return clave < o.clave;
        return distancia < o.distancia;
    }
};

struct medida_t {
    double colisiones = 0;
    double candidatos = 0;
    double recall_1 = 0;
    double recall_10 = 0;
    double recall_50 = 0;
    double milisegundos = 0;
    double percentil_95 = 0;
    double distancias = 0;
    double minimo_50 = 1;
};

inline double segundos(reloj_t::time_point t0) { return chrono::duration<double>(reloj_t::now() - t0).count(); }

inline datos_t leer(const string& ruta) {
    ifstream f(ruta, ios::binary);
    datos_t d;

    f.read(reinterpret_cast<char*>(&d.cantidad), 4);
    f.read(reinterpret_cast<char*>(&d.dimensiones), 4);

    d.valores.resize(size_t(d.cantidad) * d.dimensiones);
    f.read(reinterpret_cast<char*>(d.valores.data()), d.valores.size() * sizeof(float));

    return d;
}

inline vector<vector<vecino_t>> calcular_referencia(const datos_t& base, const datos_t& consultas, const string& ruta,
                                                    double& tiempo) {
    vector<vector<vecino_t>> ref(consultas.cantidad);
    auto t0 = reloj_t::now();

    ofstream out(ruta);
    out << setprecision(12) << "[\n";

    for (size_t q = 0; q < consultas.cantidad; ++q) {
        vector<vecino_t> vec(base.cantidad);
        const float* pq = consultas.fila(q);

        for (size_t p = 0; p < base.cantidad; ++p) {
            const float* pb = base.fila(p);
            double dist = 0;
            for (size_t k = 0; k < base.dimensiones; ++k) {
                double dif = double(pb[k]) - double(pq[k]);
                dist += dif * dif;
            }
            if (p == identificadores[q])
                dist = numeric_limits<double>::infinity();
            vec[p] = {dist, p};
        }

        partial_sort(vec.begin(), vec.begin() + 50, vec.end());
        vec.resize(50);
        ref[q] = vec;

        if (q > 0)
            out << ",\n";
        out << "{\"consulta\":" << q << ",\"vecinos\":[";
        for (size_t i = 0; i < vec.size(); ++i) {
            if (i > 0)
                out << ',';
            out << "{\"id\":" << vec[i].clave << ",\"distancia_l2_cuadrado\":" << vec[i].distancia << '}';
        }
        out << "]}";
        if ((q + 1) % 20 == 0)
            cout << "Referencia exacta " << q + 1 << '/' << consultas.cantidad << endl;
    }

    out << "\n]\n";
    tiempo = segundos(t0);
    return ref;
}

inline void escribir_medida(ostream& out, const medida_t& m) {
    out << setprecision(10) << "{\"alfa\":" << m.colisiones << ",\"beta\":" << m.candidatos
        << ",\"recall_1\":" << m.recall_1 << ",\"recall_10\":" << m.recall_10 << ",\"recall_50\":" << m.recall_50
        << ",\"recall_50_minimo\":" << m.minimo_50 << ",\"latencia_media_ms\":" << m.milisegundos
        << ",\"latencia_p95_ms\":" << m.percentil_95 << ",\"consultas_por_segundo\":" << 1000.0 / m.milisegundos
        << ",\"distancias_completas_media\":" << m.distancias << '}';
}

inline medida_t evaluar(const index_dense_t& indice, const datos_t& consultas, const vector<vector<vecino_t>>& ref,
                        double alfa, double beta, const string& detalle = "", const string& metodo = "TACO") {
    medida_t m;
    m.colisiones = alfa;
    m.candidatos = beta;

    ofstream out;
    if (!detalle.empty()) {
        out.open(detalle);
        out << setprecision(12) << "[\n";
    }

    vector<double> lat;
    lat.reserve(consultas.cantidad);

    for (size_t q = 0; q < consultas.cantidad; ++q) {
        auto t0 = reloj_t::now();
        auto res = indice.search(consultas.fila(q), 51);
        double ms = segundos(t0) * 1000;
        lat.push_back(ms);

        vector<size_t> pos;
        for (size_t i = 0; i < res.size() && pos.size() < 50; ++i)
            if (get_key(res[i].member) != identificadores[q])
                pos.push_back(i);

        size_t a1 = 0, a10 = 0, a50 = 0;
        for (size_t i = 0; i < 50; ++i) {
            size_t clave = get_key(res[pos[i]].member);
            for (size_t j = 0; j < 50; ++j) {
                if (clave != ref[q][j].clave)
                    continue;
                ++a50;
                if (i < 10 && j < 10)
                    ++a10;
                if (i == 0 && j == 0)
                    ++a1;
            }
        }

        auto formato = cout.flags();
        auto precision = cout.precision();
        cout << left << setw(14) << metodo
             << " consulta=" << right << setw(2) << q + 1
             << fixed << setprecision(4)
             << " recall@50=" << a50 / 50.0
             << setprecision(3) << " tiempo_ms=" << setw(10) << ms
             << " distancias=" << setw(8) << res.computed_distances << '\n';
        cout.flags(formato);
        cout.precision(precision);

        m.recall_1 += a1;
        m.recall_10 += a10 / 10.0;
        m.recall_50 += a50 / 50.0;
        m.minimo_50 = min(m.minimo_50, a50 / 50.0);
        m.distancias += res.computed_distances;

        if (out.is_open()) {
            if (q > 0)
                out << ",\n";
            out << "{\"consulta\":" << q << ",\"recall_10\":" << a10 / 10.0 << ",\"recall_50\":" << a50 / 50.0
                << ",\"latencia_ms\":" << ms << ",\"distancias_completas\":" << res.computed_distances
                << ",\"vecinos\":[";
            for (size_t i = 0; i < 50; ++i) {
                if (i > 0)
                    out << ',';
                out << "{\"id\":" << get_key(res[pos[i]].member)
                    << ",\"distancia_l2_cuadrado\":" << res[pos[i]].distance << '}';
            }
            out << "]}";
        }
    }

    if (out.is_open())
        out << "\n]\n";

    double n = consultas.cantidad;
    m.recall_1 /= n;
    m.recall_10 /= n;
    m.recall_50 /= n;
    m.distancias /= n;
    m.milisegundos = accumulate(lat.begin(), lat.end(), 0.0) / n;

    sort(lat.begin(), lat.end());
    m.percentil_95 = lat[size_t(ceil(0.95 * lat.size())) - 1];
    return m;
}

inline size_t leer_entero(const char* texto) { return stoull(texto); }

inline void consultar_punto(const index_dense_t& indice, const datos_t& base, size_t punto, size_t cantidad) {
    auto t0 = reloj_t::now();
    auto res = indice.search(base.fila(punto), cantidad + 1);
    double ms = segundos(t0) * 1000;

    cout << "Punto consultado: " << punto << "\nID vecino\tDistancia L2 al cuadrado\n";

    size_t mostrados = 0;
    for (size_t i = 0; i < res.size() && mostrados < cantidad; ++i) {
        size_t v = get_key(res[i].member);
        if (v == punto)
            continue;
        cout << v << '\t' << setprecision(12) << res[i].distance << '\n';
        ++mostrados;
    }

    cout << "Vecinos retornados: " << mostrados << "\nTiempo de consulta: " << ms << " ms\n";
}
inline void imprimir_tabla(const string& metodo, const string& nombre, const datos_t& base,
                           double indizado, const medida_t& medida) {
    auto formato=cout.flags();
    auto precision=cout.precision();
    cout<<"\nMetodo: "<<metodo<<"  Dataset: "<<nombre
        <<"\nPuntos: "<<base.cantidad<<"  Dimensiones: "<<base.dimensiones
        <<"  Consultas: 50  k: 50\n";
    cout<<" "<<left<<setw(32)<<"Metrica"<<"  "<<setw(18)<<"Valor"<<" \n";
    cout<<fixed<<setprecision(4);
    cout<<" "<<left<<setw(32)<<"Recall@50 (%)"<<"  "<<right<<setw(18)<<medida.recall_50*100<<" \n";
    cout<<" "<<left<<setw(32)<<"Tiempo de indizado (s)"<<"  "<<right<<setw(18)<<indizado<<" \n";
    cout<<" "<<left<<setw(32)<<"Consulta promedio (ms)"<<"  "<<right<<setw(18)<<medida.milisegundos<<" \n";
    cout<<" "<<left<<setw(32)<<"Consulta percentil 95 (ms)"<<"  "<<right<<setw(18)<<medida.percentil_95<<" \n";
    cout<<" "<<left<<setw(32)<<"Distancias por consulta"<<"  "<<right<<setw(18)<<medida.distancias<<" \n";
    cout.flags(formato);
    cout.precision(precision);
}

inline string carpeta_resultados(const string& carpeta) {
    string ruta=carpeta+"/resultados";
#ifdef _WIN32
    int estado=_mkdir(ruta.c_str());
#else
    int estado=mkdir(ruta.c_str(),0755);
#endif
    if(estado!=0) {
        struct stat informacion;
        if(errno!=EEXIST || stat(ruta.c_str(),&informacion)!=0 || !(informacion.st_mode & S_IFDIR))
            throw runtime_error("No se puede crear la carpeta: "+ruta);
    }
    return ruta;
}
