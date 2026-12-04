#include <iostream>
#include <cstring>

#include "Jugador.h"
using namespace std;

Jugador::Jugador(int idj,int idc,int idcon,int dors,const char* nom,const char* apellido,const char* pos,bool est)
{
    _idClub = idc;
    _idContrato = idcon;
    _idJugador = idj;
    _dorsal = dors;
    strcpy(_nombre,nom);
    strcpy(_apellido,apellido);
    strcpy(_posicion,pos);
    _estado = est;
}

void Jugador::mostrar()
{
    cout<< "******************************************"<<endl;
    cout <<"Nombre: "<<_nombre  <<endl;
    cout <<"Apellido: "<<_apellido  <<endl;
    cout <<"ID Jugador: "<<_idJugador  <<endl;
    cout <<"ID del Club: "<<_idClub  <<endl;
    cout <<"Dorsal: "<<_dorsal  <<endl;
    cout <<"Posicion: "<<_posicion  <<endl;
    cout <<"Fecha de Nacimiento: " <<endl;
    _fechaNacimiento.mostrar();
    cout<<endl;
    if(_estado)
    {
        cout<<"Estado: Activo"<<endl;
    }else{
    cout<<"Estado: Inactivo"<<endl;
    }
    cout<< "******************************************"<<endl;
}

void Jugador::cargar(bool mod)
{
    if (!mod)
    {
        cout << "ID Jugador: " << endl;
        cin >> _idJugador;
        cin.ignore();

        cout << "Nombre: " << endl;
        cin.getline(_nombre, 30);
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
        }

        cout << "Apellido: " << endl;
        cin.getline(_apellido, 30);
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
        }

        cout << "ID del Club: " << endl;
        cin >> _idClub;

        cout << "Dorsal: " << endl;
        cin >> _dorsal;

        cin.ignore();
        cout<< "Posicion: "<<endl;
        cin.getline(_posicion,30);
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
        }

        cout <<"Fecha de Nacimiento: " <<endl;
        _fechaNacimiento.cargar();
    }
    else
    {
        cin.ignore();

        cout << "Nombre: " << endl;
        cin.getline(_nombre, 30);
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
        }

        cout << "Apellido: " << endl;
        cin.getline(_apellido, 30);
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
        }

        cout << "Dorsal: " << endl;
        cin >> _dorsal;

        cin.ignore();
        cout<< "Posicion: "<<endl;
        cin.getline(_posicion,30);
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
        }
        cout <<"Fecha de Nacimiento: "<<endl;
        _fechaNacimiento.cargar();
    }
}




void Jugador::setIdJugador(int idj)
{
    _idJugador = idj;
}
void Jugador::setIdClub(int idc)
{
    _idClub = idc;
}
void Jugador::setIdContrato(int idcon)
{
    _idContrato = idcon;
}

void Jugador::setDorsal(int dor)
{
    _dorsal = dor;
}
void Jugador::setFechaNacimiento(Fecha nac)
{
    _fechaNacimiento = nac;
}
void Jugador::setNombre(const char* nom)
{
    strcpy(_nombre,nom);
}
void Jugador::setApellido(const char* ape)
{
    strcpy(_apellido,ape);
}
void Jugador::setPosicion(const char* pos)
{
    strcpy(_posicion,pos);
}

void Jugador::setEstado(bool est)
{
    _estado = est;
}

int Jugador::getIdJugador()
{
    return _idJugador;
}
int Jugador::getIdClub()
{
    return _idClub;
}
int Jugador::getIdContrato()
{
    return _idContrato;
}
int Jugador::getDorsal()
{
    return _dorsal;
}
Fecha Jugador::getFechaNacimiento()
{
    return _fechaNacimiento;
}
const char* Jugador::getNombre()
{
    return _nombre;
}

const char* Jugador::getApellido()
{
    return _apellido;
}
const char* Jugador::getPosicion()
{
    return _posicion;
}

bool  Jugador::getEstado()
{
    return _estado;
}











