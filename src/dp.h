#ifndef DP_H
#define DP_H

#include "bn_vector.h"

namespace dp
{

    // DP bottom-up (tabla): suma maxima de un subrango contiguo.
    // Estilo clase: MaxRangeSum (Tema-03-Programacion-Dinamica).
    int max_range_sum(const bn::vector<int, 128>& values);

    // DP bottom-up (tabla): costo minimo para llegar al final.
    // Transicion: dp[i] = cost[i] + min(dp[i-1], dp[i-2]).
    // Caso general de DP por decisiones con subproblemas superpuestos.
    int min_cost_to_end(const bn::vector<int, 128>& cost);

}

#endif
