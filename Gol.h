#pragma once

#include <iostream>

enum class TipoGol
{
    JUGADA = 1,
    TIRO_LIBRE = 2,
    CORNER = 3,
    PENAL = 4
};


class Gol
{
private:
    int _idJugador;
    int _idPartido;
    int _idClub;
    int _minuto;
    TipoGol _tipo;
    bool _estado;

public:
    Gol(int idj=-1, int idp=-1, int idc=-1, int minu=-1, bool est = true,TipoGol tipo = TipoGol::JUGADA);

    void cargarTipo();
    void cargar(bool mod);
    void mostrar();

    void setIdJugador(int idj);
    void setIdPartido(int idp);
    void setIdClub(int idc);
    void setMinuto(int minu);
    void setEstado(bool est);
    void setTipo(TipoGol tipo);

    int getIdJugador();
    int getIdPartido();
    int getIdClub();
    int getMinuto();
    TipoGol getTipo();
    bool getEstado();
};
