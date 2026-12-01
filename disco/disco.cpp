#ifndef DISCO_H
#define DISCO_H
#include <vector>

struct Disco
{
    int tamanoBloqueKB;
    std::vector<char> bloques;
};

void iniciarDisco(Disco &disco, int bloqueKB, long long cantidadBloques);
long long contarBloquesLibres(const Disco &disco);

#endif

#include "disco.h"

void iniciarDisco(Disco &disco, int bloqueKB, long long cantidadBloques)
{
    disco.tamanoBloqueKB = bloqueKB;
    disco.bloques.assign(cantidadBloques, 0);
}

long long contarBloquesLibres(const Disco &disco)
{
    long long libres = 0;

    for (char bloque : disco.bloques)
    {
        if (bloque == 0)
        {
            libres++;
        }
    }

    return libres;
}


long long mayorEspacioLibre(const Disco &disco)
{
    long long consecutivos = 0;
    long long mayor = 0;

    for (char bloque : disco.bloques)
    {
        if (bloque == 0)
        {
            consecutivos++;

            if (consecutivos > mayor)
            {
                mayor = consecutivos;
            }
        }
        else
        {
            consecutivos = 0;
        }
    }

    return mayor;
}

double calcularFragmentacion(const Disco &disco)
{
    long long libres = contarBloquesLibres(disco);

    if (libres == 0)
    {
        return 0.0;
    }

    long long mayor = mayorEspacioLibre(disco);

    return (1.0 - static_cast<double>(mayor) / libres) * 100.0;
}
