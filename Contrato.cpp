#include <iostream>
#include <cstring>

#include "Contrato.h"
#include "Fecha.h"


using namespace std;

Contrato::Contrato(int idcon,int idjug,int idclu,Fecha fi,Fecha ff,float monto,float sal,const char* obj,bool est)
{
    _idContrato = idcon;
    _idJugador = idjug;
    _idClub = idclu;
    _montoTransferencia = monto;
    _salarioMensual =sal;
    strcpy(_objetivos,obj);
    _estado = est;
    _fechaInicio = fi;
    _fechaFin = ff;
}

void Contrato::cargar(bool mod)
{

    if(!mod){
    cout<< "********************************************"<<endl;
    cout<< "ID del contrato: "<<endl;
    cin>>_idContrato;
    cout<<" ID del Jugador: "<<endl;
    cin>>_idJugador;
    cout<< "ID del Club: "<<endl;
    cin>>_idClub;
    cout<< "Monto de la Transferencia: $";
    cin>>_montoTransferencia;
    cout<<endl;

    do{
    cout<< "Fecha de inicio: " <<endl;
    _fechaInicio.cargar();
    cout<< "Fecha de fin: "<<endl;
    _fechaFin.cargar();

    if(_fechaInicio > _fechaFin)
    {
        system("cls");
        cout<< "LA FECHA DE INICIO NO PUEDE SER DESPUES DE LA FECHA DE FIN"<<endl;
        system("pause");
    }

    } while(_fechaInicio > _fechaFin);

    cout<< "Salario mensual: "<<endl;
    cin>>_salarioMensual;
    cin.ignore();
    cout<< "Objetivos: "<<endl;
    cin.getline(_objetivos,100);
    if(cin.fail())
    {
        cin.clear();
        cin.ignore(1000,'\n');
    }
    cout<< "********************************************"<<endl;
    }else{
    cout<< "********************************************"<<endl;
    cout<< "Monto de la Transferencia: $";
    cin>>_montoTransferencia;
    cout<<endl;
    do{
    cout<< "Fecha de inicio: " <<endl;
    _fechaInicio.cargar();
    cout<< "Fecha de fin: "<<endl;
    _fechaFin.cargar();

    if(_fechaInicio > _fechaFin)
    {
        system("cls");
        cout<< "LA FECHA DE INICIO NO PUEDE SER DESPUES DE LA FECHA DE FIN"<<endl;
        system("pause");
    }

    } while(_fechaInicio > _fechaFin);
    cout<< "Salario mensual: "<<endl;
    cin>>_salarioMensual;
    cin.ignore();
    cout<< "Objetivos: "<<endl;
    cin.getline(_objetivos,100);
    if(cin.fail())
    {
        cin.clear();
        cin.ignore(1000,'\n');
    }
    cout<< "********************************************"<<endl;
    }

}
void Contrato::mostrar()
{
    cout<< "********************************************"<<endl;
    cout<< "ID del contrato: "<<_idContrato<<endl;
    cout<<" ID del Jugador: "<<_idJugador<<endl;
    cout<< "ID del Club: "<<_idClub<<endl;
    cout<< "Monto de la Transferencia: "<<_montoTransferencia<<"$"<<endl;
    cout<< "Fecha de inicio: " <<endl;
    _fechaInicio.mostrar();
    cout<<endl;
    cout<< "Fecha de fin: "<<endl;
    _fechaFin.mostrar();
    cout<<endl;
    cout<< "Salario mensual: "<<_salarioMensual<<"$"<<endl;
    cout<< "Objetivos: "<<_objetivos<<endl;
    if(_estado)
    {
        cout<< "Estado: Activo"<<endl;
    }else
    {
        cout<< "Estado: Inactivo"<<endl;
    }
    cout<< "********************************************"<<endl;

}

void Contrato::setIdClub(int idc)
{
    _idClub = idc;
}

void Contrato::setSalarioMensual(float sal)
{
    _salarioMensual = sal;
}
void Contrato::setIdContrato(int id)
{
    _idContrato = id;
}
void Contrato::setIdJugador(int idj)
{
    _idJugador = idj;
}
void Contrato::setFechaInicio(Fecha fecha)
{
    _fechaInicio = fecha;
}
void Contrato::setFechaFin(Fecha fechafin)
{
    _fechaFin = fechafin;
}
void Contrato::setMontoTransfer(float monto)
{
    _montoTransferencia = monto;
}
void Contrato::setObjetivos(const char* obj)
{
    strcpy(_objetivos,obj);
}
void Contrato::setEstado(bool est)
{
    _estado = est;
}

int Contrato::getIdClub()
{
    return _idClub;
}

int Contrato::getIdJugador()
{
    return _idJugador;
}
int Contrato::getIdContrato()
{
    return _idContrato;
}

Fecha Contrato::getFechaFin()
{
    return _fechaFin;
}

Fecha Contrato::getFechaInicio()
{
    return _fechaInicio;
}

float Contrato::getMontoTransferencia()
{
    return _montoTransferencia;
}

bool Contrato::getEstado()
{
    return _estado;
}

float Contrato:: getSalarioMensual()
{
    return _salarioMensual;
}

const char* Contrato::getObjetivos()
{
    return _objetivos;
}
