#pragma once

#include "../motor_taco.hpp"

namespace unum {
namespace usearch {

inline double motor_taco_t::distancia(vector<double> const& primero, vector<double> const& segundo, size_t inicio) {
        double resultado = 0;
        for (size_t dimension = 0; dimension < segundo.size(); dimension++) {
            double diferencia = primero[inicio + dimension] - segundo[dimension];
            resultado = resultado +  diferencia * diferencia;
        }
        return resultado;
    }

inline size_t motor_taco_t::centro_cercano(vector<double> const& punto, vector<vector<double> > const& centros, size_t inicio) {
        size_t elegido = 0;
        double mejor = distancia(punto, centros[0], inicio);
        for (size_t centro = 1; centro < centros.size(); ++centro) {
            double actual = distancia(punto, centros[centro], inicio);
            if (actual < mejor) {
                elegido = centro;
                mejor = actual;
            }
        }
        return elegido;
    }

inline vector<vector<double> > motor_taco_t::agrupar(vector<vector<double> > const& datos, size_t inicio, size_t ancho) const { 
        size_t cantidad_centros = ancho ? (min)(configuracion_.centroides_por_mitad, datos.size()) : 1;
        vector<vector<double> > centros(cantidad_centros, vector<double>(ancho));
        vector<double> distancias(datos.size(), (numeric_limits<double>::max)());
        size_t elegido = 0;
        for (size_t centro = 0; centro < cantidad_centros; ++centro) {
            for (size_t dimension = 0; dimension < ancho; ++dimension) {

                centros[centro][dimension] = datos[elegido][inicio + dimension];
            }
            for (size_t punto = 0; punto < datos.size(); ++punto) {

                distancias[punto] = (min)(distancias[punto], distancia(datos[punto], centros[centro], inicio));
            }
            elegido = max_element(distancias.begin(), distancias.end()) - distancias.begin();
        }
        vector<size_t> asignaciones(datos.size(), cantidad_centros);
        for (size_t iteracion = 0; iteracion < configuracion_.iteraciones; iteracion++) 
        {
            vector<vector<double> > sumas(cantidad_centros, vector<double>(ancho, 0));
            vector<size_t> cantidades(cantidad_centros, 0);
            bool cambio = false;
            for (size_t punto = 0; punto < datos.size(); ++punto)
            {

                size_t centro = centro_cercano(datos[punto], centros, inicio);
                
                cambio = cambio || asignaciones[punto] != centro;
                asignaciones[punto] = centro;
                cantidades[centro]++;
                for (size_t dimension = 0; dimension < ancho; ++dimension) {

                    sumas[centro][dimension] += datos[punto][inicio + dimension];
                }
             }
            for (size_t centro = 0; centro < cantidad_centros; ++centro)
            {

                if (cantidades[centro]) {

                    for (size_t dimension = 0; dimension < ancho; ++dimension) {

                        centros[centro][dimension] = sumas[centro][dimension] / cantidades[centro];
                    }
                }
            }
            if (!cambio) 
            {

                break;
            }
        }
        return centros;
    }

}
}
