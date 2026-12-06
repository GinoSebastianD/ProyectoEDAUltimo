#pragma once

#include "taco/configuracion.hpp"




namespace unum {
namespace usearch {

class motor_taco_t {

    struct subespacio_t {
        vector<vector<double> > centroides_izquierda;
        vector<vector<double> > centroides_derecha;
        map<pair<size_t, size_t>, vector<size_t> > celdas;
    };

    configuracion_taco_t configuracion_;
    size_t cantidad_ = 0;
    size_t dimensiones_ = 0;
    size_t ancho_ = 0; 
    vector<double> media_;
    vector<vector<double> > proyecciones_;
    vector<subespacio_t> subespacios_;

    static double distancia(vector<double> const& primero, vector<double> const& segundo, size_t inicio);

    static size_t centro_cercano(vector<double> const& punto, vector<vector<double> > const& centros, size_t inicio);

    vector<vector<double> > agrupar(vector<vector<double> > const& datos, size_t inicio, size_t ancho) const;

    static void descomponer(vector<vector<double> >& covarianza, vector<vector<double> >& autovectores);

    vector<double> transformar(vector<double> const& punto) const;

    static vector<pair<double, size_t>> ordenar_centros(vector<double> const& consulta, vector<vector<double> > const& centros, size_t inicio);

    size_t preparar_configuracion(vector<vector<double> > const& datos, configuracion_taco_t configuracion);

    void calcular_media(vector<vector<double> > const& datos);

    vector<vector<double> > calcular_covarianza(vector<vector<double> > const& datos) const;

    void distribuir_ejes(vector<vector<double> > const& covarianza, vector<vector<double> > const& autovectores, size_t cantidad_subespacios);

    void construir_indices(vector<vector<double> > const& transformados, size_t cantidad_subespacios);

  public:
    bool configurar_busqueda(double proporcion_colisiones, double proporcion_candidatos) {
        if (!(proporcion_colisiones > 0 && proporcion_colisiones <= 1 && proporcion_candidatos > 0 && proporcion_candidatos <= 1)) {
            return false;
        }
        configuracion_.proporcion_colisiones = proporcion_colisiones;
        configuracion_.proporcion_candidatos = proporcion_candidatos;
        return true;
    }
    
    void construir(vector<vector<double> > const& datos, configuracion_taco_t configuracion);

    vector<size_t> contar_colisiones(vector<double> const& consulta) const;

    size_t umbral(vector<size_t> const& colisiones) const;

    size_t cantidad() const { 
        return cantidad_; 
    }
    size_t dimensiones() const { 
        return dimensiones_; 
    }
    size_t numero_subespacios() const {
        return subespacios_.size(); 
    }

    size_t memoria() const {
        size_t total = media_.capacity() * sizeof(double) + proyecciones_.capacity() * sizeof(vector<double>);
        for (auto const& eje : proyecciones_) {

            total = total +  eje.capacity() * sizeof(double);
        }
        total = total + subespacios_.capacity() * sizeof(subespacio_t);
        for (auto const& subespacio : subespacios_) 
        {
            total = total + (subespacio.centroides_izquierda.capacity() + subespacio.centroides_derecha.capacity()) * sizeof(vector<double>);
            for (auto const& centro : subespacio.centroides_izquierda) 
            {

                total = total + centro.capacity() * sizeof(double);
            }
            for (auto const& centro : subespacio.centroides_derecha)
            {

                total = total + centro.capacity() * sizeof(double);
            }
            for (auto const& celda : subespacio.celdas) 
            {

                total = total + sizeof(celda) + 4 * sizeof(void*) + celda.second.capacity() * sizeof(size_t);
            }         

        }
        return total;
    }
};


}
}

#include "taco/agrupamiento.hpp"
#include "taco/transformacion.hpp"
#include "taco/indice_invertido.hpp"
#include "taco/colisiones.hpp"
#include "taco/construccion.hpp"
