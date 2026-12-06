#pragma once

#include "../motor_taco.hpp"

namespace unum {
namespace usearch {

inline void motor_taco_t::descomponer(vector<vector<double> >& covarianza, vector<vector<double> >& autovectores) {
        size_t dimensiones = covarianza.size();
        autovectores.assign(dimensiones, vector<double>(dimensiones, 0));
        double escala = 0;
        for (size_t dimension = 0; dimension < dimensiones; ++dimension) 
        {
            autovectores[dimension][dimension] = 1;
            escala = (max)(escala, abs(covarianza[dimension][dimension]));
        }
        if (!escala) 
        {
            return;
        }
        double tolerancia = escala * 1e-12;

        for (size_t barrido = 0; barrido < 80; ++barrido) 
        {
            double mayor = 0;
            for (size_t primero = 0; primero < dimensiones; ++primero){
                for (size_t segundo = primero + 1; segundo < dimensiones; ++segundo) {

                    double cruzado = covarianza[primero][segundo];
                    mayor = (max)(mayor, abs(cruzado));
                    if (abs(cruzado) <= tolerancia) {

                        continue;
                    }
                    double angulo = 0.5 * atan2(2 * cruzado, covarianza[segundo][segundo] - covarianza[primero][primero]);
                    
                    double coseno = cos(angulo);
                    double seno = sin(angulo);

                    double d_primera = covarianza[primero][primero];
                    double d_segunda = covarianza[segundo][segundo];

                    covarianza[primero][primero] = coseno * coseno * d_primera - 2 * seno * coseno * cruzado + seno * seno * d_segunda;
                   
                    covarianza[segundo][segundo] = seno * seno * d_primera + 2 * seno * coseno * cruzado + coseno * coseno * d_segunda;
                    
                    covarianza[primero][segundo] = covarianza[segundo][primero] = 0;
                    
                    for (size_t dimension = 0; dimension < dimensiones; ++dimension) {
                        if (dimension != primero && dimension != segundo) { 
                            
                            double vprimero = covarianza[dimension][primero];

                            double vsegundo = covarianza[dimension][segundo];

                            covarianza[dimension][primero] = covarianza[primero][dimension] = coseno * vprimero - seno * vsegundo;

                            covarianza[dimension][segundo] = covarianza[segundo][dimension] = seno * vprimero + coseno * vsegundo;
                        }
                        
                        double vprimeroautovector = autovectores[dimension][primero];
                        double vsegundoautovector = autovectores[dimension][segundo];

                        autovectores[dimension][primero] = coseno * vprimeroautovector - seno * vsegundoautovector;
                        autovectores[dimension][segundo] = seno * vprimeroautovector + coseno * vsegundoautovector;
                    }
                }
            }
            if (mayor <= tolerancia) { 

                return;
            }
        }
        throw runtime_error("no convergio");
    }

inline vector<double> motor_taco_t::transformar(vector<double> const& punto) const {
        if (punto.size() != dimensiones_)
        {
            throw invalid_argument("difrnt dimension");
        }
        vector<double> resultado(proyecciones_.size(), 0);
        for (size_t dimension = 0; dimension < dimensiones_; ++dimension) 
        {
            
            for (size_t eje = 0; eje < proyecciones_.size(); ++eje) 
            {

                resultado[eje] += (punto[dimension] - media_[dimension]) * proyecciones_[eje][dimension];
            }
        }
        return resultado;
    }

inline void motor_taco_t::calcular_media(vector<vector<double> > const& datos) {
        media_.assign(dimensiones_, 0);
        for (size_t punto = 0; punto < cantidad_; ++punto) 
        {
            if (datos[punto].size() != dimensiones_) 
            {
                throw invalid_argument("diferencia de dimensiones");
            }
            for (size_t dimension = 0; dimension < dimensiones_; ++dimension) 
            {
                
                media_[dimension] += datos[punto][dimension] / cantidad_;
            }
        }
    }

inline vector<vector<double> > motor_taco_t::calcular_covarianza(vector<vector<double> > const& datos) const {
        vector<vector<double> > covarianza(dimensiones_, vector<double>(dimensiones_, 0));
        for (size_t punto = 0; punto < cantidad_; ++punto) 
        {

            for (size_t primero = 0; primero < dimensiones_; ++primero) 
            {

                for (size_t segundo = primero; segundo < dimensiones_; ++segundo) 
                {

                  if (cantidad_ > 1) 
                  {
                        covarianza[primero][segundo] = covarianza[primero][segundo] + (datos[punto][primero] - media_[primero]) * (datos[punto][segundo] - media_[segundo]) / (cantidad_ - 1);
                  } 
                  else 
                  {
                        covarianza[primero][segundo] =  covarianza[primero][segundo] + (datos[punto][primero] - media_[primero]) * (datos[punto][segundo] - media_[segundo]);
                    }
                }
            }
        }


        for (size_t primero = 0; primero < dimensiones_; ++primero) 
        {

            for (size_t segundo = primero; segundo < dimensiones_; ++segundo) 
            {
                
                covarianza[segundo][primero] = covarianza[primero][segundo];
            }
        }
        return covarianza;
    }

inline void motor_taco_t::distribuir_ejes(vector<vector<double> > const& covarianza, vector<vector<double> > const& autovectores, size_t cantidad_subespacios) {
        vector<size_t> orden(dimensiones_);
        iota(orden.begin(), orden.end(), 0);

        stable_sort(orden.begin(), orden.end(), [&](size_t primero, size_t segundo) 
        {
            return covarianza[primero][primero] > covarianza[segundo][segundo];
        });
        
        double mayor = (max)(0.0, covarianza[orden[0]][orden[0]]);
        double piso = (max)(mayor * 1e-12, (numeric_limits<double>::min)());
        double menor = (max)(piso, covarianza[orden.back()][orden.back()]);


        vector<vector<size_t> > grupos(cantidad_subespacios);
        vector<double> entropias(cantidad_subespacios, 0);

        for (size_t posicion = 0; posicion < cantidad_subespacios * ancho_; ++posicion) 
        {
            size_t elegido = cantidad_subespacios;
            for (size_t grupo = 0; grupo < cantidad_subespacios; ++grupo) 
            {
                if (grupos[grupo].size() < ancho_ && (elegido == cantidad_subespacios || entropias[grupo] < entropias[elegido]))
                {
                    elegido = grupo;
                }
            }
            size_t eje = orden[posicion];
            grupos[elegido].push_back(eje);
            entropias[elegido] = entropias[elegido] + log((max)(piso, covarianza[eje][eje])) - log(menor);
        }

        
        proyecciones_.clear();
        for (size_t grupo = 0; grupo < cantidad_subespacios; ++grupo) 
        {

            for (size_t posicion = 0; posicion < ancho_; ++posicion) 
            {
                
                vector<double> eje(dimensiones_);
                
                for (size_t dimension = 0; dimension < dimensiones_; ++dimension)
                {

                    eje[dimension] = autovectores[dimension][grupos[grupo][posicion]];
                }
                proyecciones_.push_back(eje);
            }
        }
        


    }

}
}
