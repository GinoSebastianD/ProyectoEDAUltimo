#pragma once

#include "../motor_taco.hpp"

namespace unum {
namespace usearch {

inline void motor_taco_t::construir_indices(vector<vector<double> > const& transformados, size_t cantidad_subespacios) {
        subespacios_.assign(cantidad_subespacios, subespacio_t()); 
        size_t mitad = (ancho_ + 1) / 2; 

        for (size_t grupo = 0; grupo < cantidad_subespacios; ++grupo) 
        {
            subespacio_t& subespacio = subespacios_[grupo];

            size_t inicio = grupo * ancho_;
            subespacio.centroides_izquierda = agrupar(transformados, inicio, mitad);

            subespacio.centroides_derecha = agrupar(transformados, inicio + mitad, ancho_ - mitad);
          
            for (size_t punto = 0; punto < cantidad_; ++punto) 
            {
                size_t izquierda = centro_cercano(transformados[punto], subespacio.centroides_izquierda, inicio);

                size_t derecha = centro_cercano(transformados[punto], subespacio.centroides_derecha, inicio + mitad);

                subespacio.celdas[pair<size_t, size_t>(izquierda, derecha)].push_back(punto);
            }
        }
        }

}
}
