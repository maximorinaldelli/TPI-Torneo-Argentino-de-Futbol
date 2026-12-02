#pragma once
#include <cstring>
#include <iostream>
#include "Gol.h"


class ArchivoGoles
{
private:
    char _nombreArchivo[20];

public:
    ArchivoGoles(const char* nom="Goles.dat");

    bool guardarRegistro(Gol reg);
    bool modificarRegistro(Gol reg,int pos);
    bool bajaLogica(int idp, int idj, int minu);
    bool bajaLogicaxPartido(int idp);
    Gol leerRegistro(int id);
    int buscarPorId(int idpartido,int idjug, int minu );
    int contarRegistros();
    int contarGolesActivosXPartido(int idpartido, int idequipo);


};
