#include "dp.h"

namespace dp
{

    int max_range_sum(const bn::vector<int, 128>& values)
    {
        // Caso base: sin elementos, la mejor suma es 0.
        if(values.empty())
        {
            return 0;
        }

        // Tabla/estado DP (bottom-up):
        // suma = mejor suma que termina en i
        // suma_max = mejor respuesta global
        int suma = 0;
        int suma_max = values[0];

        for(int i = 0; i < values.size(); ++i)
        {
            suma += values[i];

            if(suma > suma_max)
            {
                suma_max = suma;
            }

            // Si la suma se vuelve negativa, conviene reiniciar el subrango.
            if(suma < 0)
            {
                suma = 0;
            }
        }

        return suma_max;
    }

    int min_cost_to_end(const bn::vector<int, 128>& cost)
    {
        // Casos base
        if(cost.empty())
        {
            return 0;
        }

        if(cost.size() == 1)
        {
            return cost[0];
        }

        // dp_table[i] = costo minimo para llegar a la posicion i
        int dp_table[128];
        dp_table[0] = cost[0];
        dp_table[1] = cost[1] + dp_table[0];

        // Transicion DP:
        // para llegar a i se puede venir desde i-1 o desde i-2
        for(int i = 2; i < cost.size(); ++i)
        {
            int mejor_anterior = dp_table[i - 1];
            if(dp_table[i - 2] < mejor_anterior)
            {
                mejor_anterior = dp_table[i - 2];
            }

            dp_table[i] = cost[i] + mejor_anterior;
        }

        // Respuesta: estado final
        return dp_table[cost.size() - 1];
    }

}
