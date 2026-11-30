#pragma once


class Cancha
{
private:
    int _idCancha;
    int _idClub;
    int _capacidad;
    char _direccion[40];
    char _nombre[50];
    bool _estado;

public:
    Cancha(int id = -1,int idc=-1,int cap=-1,const char* dir="null",const char* nom="null", bool est = true);
    void cargar(bool mod);
    void mostrar();

    void setIdCancha(int id);
    void setIdClub(int idc);
    void setCapacidad(int cap);
    void setDireccion(const char* dir);
    void setNombre(const char* nom);
    void setEstado(bool est);

    int getIdCancha();
    int getIdClub();
    int getCapacidad();
    const char* getNombre();
    const char* getDireccion();
    bool getEstado();

};
