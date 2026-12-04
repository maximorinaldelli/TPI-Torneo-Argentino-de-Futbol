#include "Cancha.h"
#include <cstring>
#include <iostream>

using namespace std;

Cancha::Cancha(int id,int idc, int cap,const char* dir,const char* nom, bool est)
{
    _idCancha = id;
    _idClub = idc;
    _estado = est;
    _capacidad = cap;
    strcpy(_nombre,nom);
    strcpy(_direccion,dir);

}

void Cancha::cargar(bool mod)
{

    if(!mod){
    cout<< "********************************************"<<endl;
    cout<< "ID de la Cancha: "<<endl;
    cin>>_idCancha;
    cout<<" ID del Club: "<<endl;
    cin>>_idClub;
    cout<< "Capacidad: "<<endl;
    cin>> _capacidad;

    cin.ignore();

    cout<< "Direccion: " <<endl;
    cin.getline(_direccion,40);
    if(cin.fail())
    {
        cin.clear();
        cin.ignore(1000,'\n');
    }
    cout<< "Nombre: "<<endl;
    cin.getline(_nombre,50);
    if(cin.fail())
    {
        cin.clear();
        cin.ignore(1000,'\n');
    }
    cout<< "********************************************"<<endl;

    }else{
    cout<< "********************************************"<<endl;
    cout<<" ID del Club: "<<endl;
    cin>>_idClub;
    cout<< "Capacidad: "<<endl;
    cin>> _capacidad;

    cin.ignore();

    cout<< "Direccion: " <<endl;
    cin.getline(_direccion,40);
    if(cin.fail())
    {
        cin.clear();
        cin.ignore(1000,'\n');
    }
    cout<< "Nombre: "<<endl;
    cin.getline(_nombre,50);
    if(cin.fail())
    {
        cin.clear();
        cin.ignore(1000,'\n');
    }

    cout<< "********************************************"<<endl;
    }

}
void Cancha::mostrar()
{
    cout<< "********************************************"<<endl;
    cout<< "ID de la Cancha: "<<_idCancha<<endl;
    cout<<" ID del Club: "<<_idClub<<endl;
    cout<< "Capacidad: "<<_capacidad<<endl;
    cout<< "Direccion: " <<_direccion<<endl;
    cout<< "Nombre: "<<_nombre<<endl;
    if(_estado)
    {
        cout<< "Estado: Activo"<<endl;
    }else{
    cout<< "Estado: Inactivo"<<endl;
    }
    cout<< "********************************************"<<endl;

}

void Cancha::setIdCancha(int id)
{
    _idCancha = id;
}
void Cancha::setIdClub(int idc)
{
    _idClub = idc;
}
void Cancha::setCapacidad(int cap)
{
    _capacidad = cap;
}
void Cancha::setNombre(const char* nom)
{
    strcpy(_nombre,nom);
}
void Cancha::setDireccion(const char* dir)
{
    strcpy(_direccion,dir);
}
void Cancha::setEstado(bool est)
{
    _estado = est;
}

int Cancha::getIdCancha()
{
    return _idCancha;
}
int Cancha::getIdClub()
{
    return _idClub;
}
int Cancha::getCapacidad()
{
    return _capacidad;
}
const char* Cancha::getNombre()
{
    return _nombre;
}
const char* Cancha::getDireccion()
{
    return _direccion;
}
bool Cancha::getEstado()
{
    return _estado;
}





