#pragma once

#include "algorithm"
#include "cmath"
#include "cstddef"
#include "cstdint"
#include "functional"
#include "limits"
#include "map"
#include "numeric"
#include "queue"
#include "stdexcept"
#include "utility"
#include "vector"

using namespace std;



//ESTE NO SE TOCCA PARM ND
namespace unum {
namespace usearch {
struct configuracion_taco_t
 {
    size_t subespacios = 0;
    
    size_t dimensiones_subespacio = 0;
    
    size_t centroides_por_mitad = 16;

    size_t iteraciones = 20;
    
    double proporcion_colisiones = 0.1;
    
    double proporcion_candidatos = 0.1;

    bool valida() const 
    {
        return centroides_por_mitad > 0 && iteraciones > 0 &&  proporcion_colisiones > 0 && proporcion_colisiones <= 1 &&  proporcion_candidatos > 0 && proporcion_candidatos <= 1;
    }
};

struct cabecera_taco_t {
    uint64_t subespacios = 0;
    uint64_t dimensiones_subespacio = 0;
    uint64_t centroides_por_mitad = 16;
    uint64_t iteraciones = 20;
    double proporcion_colisiones = 0.1;
    double proporcion_candidatos = 0.1;

    cabecera_taco_t() = default;
    explicit cabecera_taco_t(configuracion_taco_t const& configuracion) : subespacios(configuracion.subespacios), dimensiones_subespacio(configuracion.dimensiones_subespacio),
          centroides_por_mitad(configuracion.centroides_por_mitad), iteraciones(configuracion.iteraciones),

          proporcion_colisiones(configuracion.proporcion_colisiones),

          proporcion_candidatos(configuracion.proporcion_candidatos) {}

    configuracion_taco_t configuracion() const 
    {
        configuracion_taco_t resultado;

        resultado.subespacios = static_cast<size_t>(subespacios);

        resultado.dimensiones_subespacio = static_cast<size_t>(dimensiones_subespacio);

        resultado.centroides_por_mitad = static_cast<size_t>(centroides_por_mitad);

        resultado.iteraciones = static_cast<size_t>(iteraciones);
        resultado.proporcion_colisiones = proporcion_colisiones;
        resultado.proporcion_candidatos = proporcion_candidatos;
        return resultado;
    }

    bool valida() const 
    {
        uint64_t limite = (numeric_limits<size_t>::max)();
        return subespacios <= limite && dimensiones_subespacio <= limite && centroides_por_mitad <= limite && iteraciones <= limite && configuracion().valida();
    }
};

}
}
