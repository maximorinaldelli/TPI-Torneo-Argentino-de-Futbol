#include <iostream>
#include <cstring>

#include "Jugador.h"
using namespace std;

Jugador::Jugador(int idj,int idc,int idcon,int dors,const char* nom,const char* apellido,PosicionJuego pos,bool est)
{
    _idClub = idc;
    _idContrato = idcon;
    _idJugador = idj;
    _dorsal = dors;
    strcpy(_nombre,nom);
    strcpy(_apellido,apellido);
    _posicionJug = pos;
    _estado = est;
}
void Jugador::cargarPosicion()
{
    int opc;

    do{
    cout<< "Ingrese la posicion: \n";
    cout<< "1) Arquero. \n";
    cout<< "2) Defensor. \n";
    cout<< "3) Mediocampista. \n";
    cout<< "4) Delantero. \n";
    cin>> opc;

    switch(opc)
    {
    case 1:
        setPosicion(PosicionJuego::ARQUERO);
        break;
    case 2:
        setPosicion(PosicionJuego::DEFENSOR);
        break;
    case 3:
        setPosicion(PosicionJuego::MEDIOCAMPISTA);
        break;
    case 4:
        setPosicion(PosicionJuego::DELANTERO);
        break;
    default:
        cout<< "Opcion invalida"<<endl;
        break;
    }
    }while(opc < 1 || opc > 4);
}

void Jugador::mostrarPosicion()
{
    switch(_posicionJug)
    {
    case PosicionJuego::ARQUERO: cout<<"Arquero"<<endl; break;
    case PosicionJuego::DEFENSOR: cout<< "Defensor"<<endl; break;
    case PosicionJuego::MEDIOCAMPISTA: cout<< "Mediocampista"<<endl; break;
    case PosicionJuego::DELANTERO: cout<< "Delantero"<<endl; break;
    }
}

void Jugador::mostrar()
{
    cout<< "******************************************"<<endl;
    cout <<"Nombre: "<<_nombre  <<endl;
    cout <<"Apellido: "<<_apellido  <<endl;
    cout <<"ID Jugador: "<<_idJugador  <<endl;
    cout <<"ID del Club: "<<_idClub  <<endl;
    cout <<"Dorsal: "<<_dorsal  <<endl;
    cout <<"Posicion: ";
    mostrarPosicion();
    cout<<endl;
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

        cout<< "Posicion: "<<endl;
        cargarPosicion();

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
        cargarPosicion();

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
void Jugador::setPosicion(PosicionJuego pos)
{
    _posicionJug = pos;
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
PosicionJuego Jugador::getPosicion()
{
    return _posicionJug;
}

bool  Jugador::getEstado()
{
    return _estado;
}











