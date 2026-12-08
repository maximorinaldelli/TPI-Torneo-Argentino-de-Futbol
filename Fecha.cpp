#include <iostream>
#include <cstdlib>
#include "Fecha.h"


Fecha::Fecha(int d, int m, int a)
{
    setDia(d);
    setMes(m);
    setAnio(a);
}

void Fecha::cargar()
{
    int d = 0, m = 0, a = 0;
    do
    {
        std::cout<<"Dia: "<<std::endl;
        std::cin>>d;
        if(d<1 || d>31)
        {
            std::cout<< "Ingrese un dia valido."<<std::endl;
            system("pause");
        }
    }while(d<1 || d>31);
    do
    {
        std::cout<<"Mes: "<<std::endl;
        std::cin>>m;
        if(m<1 || m> 12)
        {
            std::cout<<"Ingrese un mes valido. "<<std::endl;
            system("pause");
        }
    }while(m<1 || m>12);

    do
    {
        std::cout<<"Anio: "<<std::endl;
        std::cin>>a;
        if(a<1700 || a>2027)
        {
            std::cout<<"Ingrese un anio valido. "<<std::endl;
            system("pause");
        }
    }while(a < 1700 || a > 2027);
    setDia(d);
    setMes(m);
    setAnio(a);

}

void Fecha::mostrar()
{
    std::cout << _dia << "/"
              << _mes << "/"
              << _anio;
}

void Fecha::setDia(int dia)
{
    if(dia >= 1 && dia <= 31)
    {
        _dia = dia;
    }
    else
    {
        _dia = -1;
    }
}

void Fecha::setMes(int mes)
{
    if(mes >= 1 && mes <= 12)
    {
        _mes = mes;
    }
    else
    {
        _mes = -1;
    }
}

void Fecha::setAnio(int anio)
{
    if(anio > 0)
    {
        _anio = anio;
    }
    else
    {
        _anio = -1;
    }
}

int Fecha::getDia() const
{
    return _dia;
}

int Fecha::getMes() const
{
    return _mes;
}

int Fecha::getAnio() const
{
    return _anio;
}

bool Fecha::operator>(Fecha otra)
{
    if(_anio != otra.getAnio())return _anio > otra.getAnio();
    if(_mes != otra.getMes())return _mes > otra.getMes();
    if(_dia != otra.getDia())return _dia > otra.getDia();
    return false;
}








