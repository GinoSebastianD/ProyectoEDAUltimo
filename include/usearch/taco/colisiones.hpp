#pragma once

#include "../motor_taco.hpp"
//ESTI NO SE TOCAAAAAA
namespace unum {
namespace usearch {

inline vector<pair<double, size_t>> motor_taco_t::ordenar_centros(vector<double> const& consulta, vector<vector<double> > const& centros, size_t inicio) {
        vector<pair<double, size_t>> orden;
        for (size_t centro = 0; centro < centros.size(); ++centro)
        {
            orden.push_back(pair<double, size_t>(distancia(consulta, centros[centro], inicio), centro));
        }
        sort(orden.begin(), orden.end());
        return orden;
}

inline vector<size_t> motor_taco_t::contar_colisiones(vector<double> const& consulta) const {
        vector<double> transformada = transformar(consulta);
        vector<size_t> colisiones(cantidad_, 0);
        size_t objetivo = static_cast<size_t>(ceil(configuracion_.proporcion_colisiones * cantidad_));
        for (size_t grupo = 0; grupo < subespacios_.size(); ++grupo)
        {
            subespacio_t const& subespacio = subespacios_[grupo];
            vector<pair<double, size_t>> izquierda = ordenar_centros(transformada, subespacio.centroides_izquierda, grupo * ancho_);

            vector<pair<double, size_t>> derecha = ordenar_centros(transformada, subespacio.centroides_derecha, grupo * ancho_ + (ancho_ + 1) / 2);

            priority_queue<pair<double, size_t>, vector<pair<double, size_t>>, greater<pair<double, size_t>> > pendientes;

            vector<size_t> posiciones(izquierda.size(), 0);

            pendientes.push(pair<double, size_t>(izquierda[0].first + derecha[0].first, 0));

            size_t recuperados = 0;

            while (!pendientes.empty() && recuperados < objetivo) 
            {
                size_t fila = pendientes.top().second;
                pendientes.pop();

                size_t columna = posiciones[fila];
                auto celda = subespacio.celdas.find(pair<size_t, size_t>(izquierda[fila].second, derecha[columna].second));

                if (celda != subespacio.celdas.end())
                {
                    recuperados += celda->second.size();
                    for (size_t posicion = 0; posicion < celda->second.size(); ++posicion)
                    {

                        colisiones[celda->second[posicion]]++;

                    }
                }
                if (!columna && fila + 1 < izquierda.size())
                {
                    pendientes.push(pair<double, size_t>(izquierda[fila + 1].first + derecha[0].first, fila + 1));
                }

                posiciones[fila]++;
                if (posiciones[fila] < derecha.size())
                {
                    pendientes.push(pair<double, size_t>(izquierda[fila].first + derecha[posiciones[fila]].first, fila));
                }
            }
        }
        return colisiones;
    }

inline size_t motor_taco_t::umbral(vector<size_t> const& colisiones) const {
        vector<size_t> cantidades(subespacios_.size() + 1, 0);
        for (size_t punto = 0; punto < colisiones.size(); ++punto)
        {
            cantidades[colisiones[punto]]++;
        }


        size_t acumulados = 0;
        size_t nivel = subespacios_.size();
        double presupuesto = configuracion_.proporcion_candidatos * cantidad_;
        while (true) 
        {
            acumulados += cantidades[nivel];
            if (!nivel || static_cast<double>(cantidades[nivel]) > presupuesto - acumulados)
            {
                return nivel;
            } 
            --nivel;
        }
    }

}
}
