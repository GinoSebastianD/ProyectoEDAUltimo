#include <usearch/index_dense.hpp>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <random>
#include <stdexcept>
#include <thread>
#include <vector>
#include <iostream>
#include <iomanip>

using namespace unum::usearch;
using namespace std;

typedef vector<vector<float> > datos_t;

std::vector<std::pair<double, std::size_t> > referencia(datos_t const& datos, std::vector<float> const& consulta) {
    std::vector<std::pair<double, std::size_t> > distancias;
    for (std::size_t punto = 0; punto < datos.size(); ++punto) {
        double distancia = 0;
        for (std::size_t dimension = 0; dimension < consulta.size(); ++dimension) {
            double diferencia = double(datos[punto][dimension]) - consulta[dimension];
            distancia += diferencia * diferencia;
        }
        distancias.push_back(std::make_pair(distancia, punto));
    }
    std::sort(distancias.begin(), distancias.end());
    return distancias;
}

void probar_busquedas() {
    mt19937 generador(17);
    normal_distribution<float> distribucion(0, 1);

    vector<vector<float> > datos(800, vector<float>(16));

    for (auto& punto : datos)
    {
        for (auto& coordenada : punto)
        {
            coordenada = distribucion(generador);
        }
    }


    metric_punned_t metric(
        16, 
        metric_kind_t::l2sq_k, 
        scalar_kind_t::f32_k);

    index_dense_t indice = index_dense_t::make(metric);


    indice.reserve(index_limits_t(1000, 4));


    configuracion_taco_t configuracion;
    configuracion.subespacios = 4;
    configuracion.dimensiones_subespacio = 4;
    configuracion.proporcion_colisiones = 0.25;
    configuracion.proporcion_candidatos = 0.3;

   
    indice.configurar_taco(configuracion);
    for (size_t punto = 0; punto < datos.size(); ++punto)
        indice.add(punto, datos[punto].data());
    indice.entrenar_taco();
   

    
    size_t aciertos = 0;
    size_t evaluaciones = 0;
    for (size_t numero = 0; numero < 60; ++numero) {
        vector<float> consulta(16);
        for (auto& coordenada : consulta) 
        {
              coordenada = distribucion(generador);
        }

        auto esperados = referencia(datos, consulta);
        auto encontrados = indice.search(consulta.data(), 10);



        evaluaciones = evaluaciones + encontrados.computed_distances;
        for (size_t posicion = 0; posicion < encontrados.size(); ++posicion) 
        {
     
            size_t clave = get_key(encontrados[posicion].member);
            for (size_t esperado = 0; esperado < 10; ++esperado) 
            {

                if (clave == esperados[esperado].second)
                {
                    aciertos = aciertos + 1;
                }
            }
        }
    }
    cout << fixed << "Recall10: " << setprecision(4) << aciertos / 600.0 << "; dist pr consulta: " << std::setprecision(1) << evaluaciones / 60.0<< "\n";
    
    indice.remove(0);
    vector<float> nuevo(16, 100);

    indice.add(900, nuevo.data());
    
    indice.add(901, datos[0].data());

    vector<unsigned char> archivo;
    indice.save_to_stream([&](void const* bloque, std::size_t cantidad) {
        auto bytes = static_cast<unsigned char const*>(bloque);
        archivo.insert(archivo.end(), bytes, bytes + cantidad);
        return true;
    });


    index_dense_t cargado;
    std::size_t posicion = 0;

    cargado.load_from_stream([&](void* bloque, std::size_t cantidad) {
        if (cantidad > archivo.size() - posicion)
            return false;
        std::memcpy(bloque, archivo.data() + posicion, cantidad);
        posicion += cantidad;
        return true;
    });


   
    indice.save("tmp_prueba_taco.usearch");
    index_dense_t vista;
    vista.view("tmp_prueba_taco.usearch");


    vista.reset();


    remove("tmp_prueba_taco.usearch");

    index_dense_t copia = indice.copy();
    indice.clear();
   
    copia.compact();
    vector<thread> hilos;
    for (size_t hilo = 0; hilo < 4; ++hilo) 
    {

        hilos.emplace_back([&]() {
            for (size_t consulta = 0; consulta < 8; ++consulta) 
            {
                copia.search(nuevo.data(), 1);
            }
        });
    }

    for (auto& hilo : hilos) {

        hilo.join();
    }
    indice.add(77, nuevo.data());
}

void probar_casos_limite() {
    for (size_t dimensiones = 1; dimensiones <= 5; ++dimensiones) {
        index_dense_t indice =
            index_dense_t::make(metric_punned_t(dimensiones, metric_kind_t::l2sq_k, scalar_kind_t::f64_k));
        indice.reserve(30);
        vector<double> punto(dimensiones, 7);

        for (std::size_t clave = 0; clave < 20; ++clave)
            indice.add(clave, punto.data());
        auto encontrados = indice.search(punto.data(), 50);
    }
    vector<vector<double>> datos(100, vector<double>(4));

    for (std::size_t punto = 0; punto < datos.size(); ++punto) {

        for (std::size_t dimension = 0; dimension < 4; ++dimension) {
            datos[punto][dimension] = std::sin(double(punto * (dimension + 1)));
        }
    }
    motor_taco_t motor;
    configuracion_taco_t configuracion;

    configuracion.proporcion_colisiones = 1;
    motor.construir(datos, configuracion);

    auto colisiones = motor.contar_colisiones(datos[0]);
    motor.umbral(colisiones);
    configuracion.proporcion_colisiones = 0;
    configuracion.valida();
    configuracion = configuracion_taco_t{};
    configuracion.subespacios = 10;

    try {
        motor.construir(datos, configuracion);
    } catch (std::invalid_argument const&) {
    }
    vector<vector<double>> cuadricula;
    for (int fila = 0; fila < 4; ++fila) {
        for (int columna = 0; columna < 4; ++columna) {
            cuadricula.push_back({double(fila), double(columna)});
        }
    }
    configuracion = configuracion_taco_t{};
    configuracion.subespacios = 1;
    configuracion.centroides_por_mitad = 4;
    configuracion.proporcion_colisiones = 0.25;
    motor.construir(cuadricula, configuracion);

    vector<double> consulta = {0.13, 0.31};
    colisiones = motor.contar_colisiones(consulta);
    vector<pair<double, size_t>> orden;
    for (size_t punto = 0; punto < cuadricula.size(); ++punto) {
        double horizontal = cuadricula[punto][0] - consulta[0];
        double vertical = cuadricula[punto][1] - consulta[1];
        orden.push_back(std::make_pair(horizontal * horizontal + vertical * vertical, punto));
    }
    sort(orden.begin(), orden.end());
    motor.configurar_busqueda(1, 0.5);
    colisiones = motor.contar_colisiones(consulta);
    motor.configurar_busqueda(0, 0.5);
    index_gt<> generico;
    generico.reserve(index_limits_t(3, 1));
    float valores[] = {0, 4, 10};
    auto metrica = [&](float consulta, index_gt<>::member_citerator_t miembro) {
        float diferencia = consulta - valores[get_slot(miembro)];
        return diferencia * diferencia;
    };
    for (size_t posicion = 0; posicion < 3; ++posicion) 
    {
        generico.add(posicion, valores[posicion], metrica);
    }
    auto resultado_generico = generico.search(4.1f, 1, metrica);
    vector<unsigned char> archivo_invalido(sizeof(cabecera_taco_t), 0);
    index_gt<> invalido;
    auto carga = invalido.load_from_stream([&](void* bloque, std::size_t cantidad) {
        if (cantidad > archivo_invalido.size())
            return false;
        std::memcpy(bloque, archivo_invalido.data(), cantidad);
        return true;
    });
    carga.error.release();
    index_dense_t coseno = index_dense_t::make(metric_punned_t(4, metric_kind_t::cos_k, scalar_kind_t::f32_k));
    coseno.reserve(2);


    float primero[] = {1, 0, 0, 0};
    float segundo[] = {0, 1, 0, 0};
    coseno.add(10, primero);
    coseno.add(20, segundo);
    auto encontrados = coseno.search(segundo, 1);
}

int main() {
    try {
        probar_busquedas();
        probar_casos_limite();
        puts("ejcuciontmrnada");
        return 0;
    } catch (exception const& error) {
        fprintf(stderr, "%s\n", error.what());
        return 1;
    }
}
