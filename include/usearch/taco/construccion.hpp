#pragma once

#include "../motor_taco.hpp"

namespace unum {
namespace usearch {

inline size_t motor_taco_t::preparar_configuracion(vector<vector<double> > const& datos, configuracion_taco_t configuracion) {
      
        configuracion_ = configuracion;
        cantidad_ = datos.size();
        dimensiones_ = datos[0].size();
        if (configuracion.dimensiones_subespacio != 0) 
        {
            ancho_ = configuracion.dimensiones_subespacio;
        } 
        else {
            if (dimensiones_ == 1) 
            {
                ancho_ = 1;
            } else 
            {
                ancho_ = 2;
            }
        }
        size_t cantidad_subespacios;

        if (configuracion.subespacios != 0) 
        {
            cantidad_subespacios = configuracion.subespacios;
        } 
        else {
            size_t disponibles = dimensiones_ / ancho_;

            if (disponibles < 8) 
            {
                cantidad_subespacios = disponibles;
            } 
            else 
            {
                cantidad_subespacios = 8;
            }
        }
        
       
        return cantidad_subespacios;
    }

inline void motor_taco_t::construir(vector<vector<double> > const& datos, configuracion_taco_t configuracion) {
        size_t cantidad_subespacios = preparar_configuracion(datos, configuracion);
        calcular_media(datos);
        vector<vector<double> > covarianza = calcular_covarianza(datos);
        
        vector<vector<double> > autovectores;
        
        descomponer(covarianza, autovectores);
        
        distribuir_ejes(covarianza, autovectores, cantidad_subespacios);

        vector<vector<double> > transformados(cantidad_); 
        for (size_t punto = 0; punto < cantidad_; ++punto) 
        {

            transformados[punto] = transformar(datos[punto]);
        }
        


        
        construir_indices(transformados, cantidad_subespacios);
    }

}
}
