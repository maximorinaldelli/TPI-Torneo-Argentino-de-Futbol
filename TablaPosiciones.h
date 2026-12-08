#pragma once
#include <iostream>
#include "ArchivoClubes.h"
#include "ArchivoPartidosh.h"
#include "Posicion.h"

enum class Clasificaciones
{
    CAMPEON,
    LIBERTADORES,
    SUDAMERICANA,
    NULA,
    DESCENSO

};

class TablaPosiciones
{
private:

    Posicion *_vec;

    int _cant;

    ArchivoClubes _archClub;
    ArchivoPartidos _archPart;

public:
    TablaPosiciones();
    ~TablaPosiciones();

    int buscarPos(int id);

    bool vaAntes(Posicion a, Posicion b);

    void calcularTabla();
    void ordenarTabla();
    void mostrarTabla();

    Clasificaciones clasificaciones(int i);
};


















