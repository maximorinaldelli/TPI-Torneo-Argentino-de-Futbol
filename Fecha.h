#pragma once


class Fecha
{
private:
    int _dia;
    int _mes;
    int _anio;

public:
    Fecha(int d=1, int m=1, int a=2000);

    void mostrar();
    void cargar();

    void setDia(int dia);
    void setMes(int mes);
    void setAnio(int anio);

    int getDia() const;
    int getMes() const;
    int getAnio() const;

    bool operator>(Fecha otra);

};
