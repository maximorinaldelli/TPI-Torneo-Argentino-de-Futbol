#include <iostream>
#include <cstring>

#include "Gol.h"
#include "Partido.h"
using namespace std;



Gol::Gol(int idj, int idp, int idc, int minu, bool est, TipoGol tipo)
{
    _idJugador = idj;
    _idPartido = idp;
    _idClub = idc;
    _minuto = minu;
    _estado = est;
    _tipo = tipo;
}

void Gol::cargarTipo()
{
    int opc;
        do{
        cout<< "Ingrese el tipo de gol:\n";
        cout << "1: Jugada \n";
        cout << "2: Tiro Libre\n";
        cout << "3: Corner \n";
        cout << "4: Penal\n";
        cin >>opc;
        switch(opc)
        {
            case 1: setTipo(TipoGol::JUGADA);break;
            case 2: setTipo(TipoGol::TIRO_LIBRE);break;
            case 3: setTipo(TipoGol::CORNER);break;
            case 4: setTipo(TipoGol::PENAL);break;
            default: cout<< "Opcion invalida, intente nuevamente\n";break;
        }
        }while(opc < 1 || opc > 4);
}
void Gol::cargar(bool mod)
{
   if(!mod){
    cout<< "***********************************************"<<endl;
    cout<< "INGRESE EL ID DEL PARTIDO: "<<endl;
    cin>>_idPartido;
    cout<< "INGRESE EL ID DEL CLUB: "<<endl;
    cin>>_idClub;
    cout<< "INGRESE EL ID DEL JUGADOR: "<<endl;
    cin>>_idJugador;

    do{
    cout<< "INGRESE EL MINUTO DEL GOL: "<<endl;
    cin>>_minuto;

    if(_minuto < 1 || _minuto > 125)
    {
        system("cls");
        cout<< "INGRESE UN MINUTO VALIDO"<<endl;
        system("pause");
    }
    }while(_minuto<1 || _minuto > 125);

    cargarTipo();
    _estado = true;

    }else{
    cout<< "***********************************************"<<endl;
    cout<< "INGRESE EL ID DEL JUGADOR: "<<endl;
    cin>>_idJugador;

    do{
    cout<< "INGRESE EL MINUTO DEL GOL: "<<endl;
    cin>>_minuto;

    if(_minuto < 1 || _minuto > 125)
    {
        system("cls");
        cout<< "INGRESE UN MINUTO VALIDO"<<endl;
        system("pause");
    }
    }while(_minuto<1 || _minuto > 125);

    cargarTipo();
    _estado = true;
    }
    }

void Gol::mostrar()
{
    cout<< "***********************************************"<<endl;
    cout<< "ID DEL PARTIDO: "<<_idPartido<<endl;
    cout<< "ID DEL CLUB: "<<_idClub<<endl;
    cout<< "ID DEL JUGADOR: "<<_idJugador<<endl;
    cout<< "MINUTO: "<<_minuto<<endl;
    cout<< "TIPO DE GOL: ";
    switch(_tipo)
    {
        case TipoGol::JUGADA: cout<< "Jugada"<<endl;break;
        case TipoGol::TIRO_LIBRE: cout<< "Tiro Libre"<<endl;break;
        case TipoGol::CORNER: cout<< "Corner"<<endl;break;
        case TipoGol::PENAL: cout<< "Penal"<<endl;break;
    }
    if(_estado)
    {
        cout<< "Estado: Activo"<<endl;
    }else
    {
        cout<< "Estado: Inactivo"<<endl;
    }
    cout<< "***********************************************"<<endl;
}
void Gol::setIdJugador(int idj)
{
    _idJugador = idj;
}
void Gol::setIdPartido(int idp)
{
    _idPartido = idp;
}
void Gol::setIdClub(int idc)
{
    _idClub = idc;
}
void Gol::setMinuto(int minu)
{
    _minuto = minu;
}
void Gol::setEstado(bool est)
{
    _estado = est;
}
void Gol::setTipo(TipoGol tipo)
{
    _tipo = tipo;
}

int Gol::getIdJugador()
{
    return _idJugador;
}
int Gol::getIdPartido()
{
    return _idPartido;
}
int Gol::getIdClub()
{
    return _idClub;
}
int Gol::getMinuto()
{
    return _minuto;
}
bool Gol::getEstado()
{
    return _estado;
}
TipoGol Gol::getTipo()
{
    return _tipo;
}

