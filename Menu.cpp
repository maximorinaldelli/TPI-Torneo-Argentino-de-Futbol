#include <iostream>
#include <cstring>

#include "Menu.h"
#include "Jugador.h"
#include "Club.h"
#include "Partido.h"
#include "Cancha.h"
#include "Gol.h"
#include "Contrato.h"
#include "Cancha.h"
#include "Partido.h"
#include "TablaPosiciones.h"
#include "Posicion.h"

#include "ArchivoJugadores.h"
#include "ArchivoClubes.h"
#include "ArchivoPartidosh.h"
#include "ArchivoContratos.h"
#include "ArchivoCancha.h"
#include "ArchivoPartidosh.h"
#include "ArchivoGoles.h"

using namespace std;

void Menu::menuPrincipal()
{
    int opc;
    do
    {
        system("cls");
        cout<<"------------------- MENU PRINCIPAL -------------------"<<endl;
        cout<<"1. MENU JUGADORES"<<endl;
        cout<<"2. MENU CLUBES"<<endl;
        cout<<"3. MENU CONTRATOS"<<endl;
        cout<<"4. MENU CANCHAS"<<endl;
        cout<<"5. MENU PARTIDOS"<<endl;
        cout<<"6. MENU GOLES"<<endl;
        cout<<"7. MENU REPORTES"<<endl;
        cout<<"8. TABLA ANUAL"<<endl;
        cout<<"0.SALIR"<<endl;
        cout<<"---------------------------------------------------"<<endl;
        cout<<"INGRESE UNA OPCION: ";
        cin>>opc;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
            opc = -1;
        }

        switch(opc)
        {
        case 1:
            menuJugadores();
            break;

        case 2:
            menuClubes();
            break;

        case 3:
            menuContratos();
            break;

        case 4:
            menuCanchas();
            break;

        case 5:
            menuPartidos();
            break;

        case 6:
            menuGoles();
            break;

        case 7:
            menuReportes();
            break;

        case 8:
        {
            TablaPosiciones reg;
            system("cls");
            reg.mostrarTabla();
            system("pause");
            break;
        }

        case 0:
            return;
        default:
            system("cls");
            cout<<"Opcion invalida, intente nuevamente"<<endl;
            system("pause");
            break;
        }
    }
    while(opc!=0);
}

void Menu::menuJugadores()
{

    int opc;
    do
    {
        system("cls");
        cout<<"------------------- MENU JUGADORES -------------------"<<endl;
        cout<<"1.CARGAR JUGADORES"<<endl;
        cout<<"2.MOSTRAR JUGADORES"<<endl;
        cout<<"3.BUSCAR JUGADOR"<<endl;
        cout<<"4.MODIFICAR JUGADOR"<<endl;
        cout<<"5.DAR DE BAJA JUGADOR"<<endl;
        cout<<"0.VOLVER"<<endl;
        cout<<"---------------------------------------------------"<<endl;
        cout<<"INGRESE UNA OPCION:"<<endl;
        cin>>opc;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
            opc = -1;
        }

        switch(opc)
        {
        case 1:
        {
            system("cls");
            Jugador reg;
            ArchivoJugadores archireg;
            ArchivoClubes archiclub;

            reg.cargar(0);
            system("cls");
            int pos = archireg.buscarPorId(reg.getIdJugador());
            if(pos != -1)
            {
                cout<<"YA EXISTE JUGADOR CON ESE ID"<<endl;
                system("pause");
                break;
            }
            if(!archiclub.estaActivo(reg.getIdClub()))
            {
                cout<< "CLUB INEXISTENTE O INACTIVO"<<endl;
                system("pause");
                break;
            }

            if(archireg.guardarRegistro(reg))
            {
                cout<< "JUGADOR GUARDADO CORRECTAMENTE."<<endl;
            }
            else
            {
                cout<< "ERROR AL CARGAR JUGADOR."<<endl;
            }
            system("pause");
            break;
        }

        case 2:
        {
            system("cls");
            Jugador reg;
            ArchivoJugadores archireg;

            system("cls");

            int cant = archireg.contarRegistros();
            if(cant == 0)
            {
                cout<<"Archivo de jugadores vacio"<<endl;
                system("pause");
                break;
            }

            for(int i=0; i<cant; i++)
            {
                reg = archireg.leerRegistro(i);
                if(reg.getEstado())
                {
                    reg.mostrar();
                    cout<<endl;
                }
            }

            system("pause");
            break;
        }
        case 3:
        {
            ArchivoJugadores archireg;
            Jugador reg;
            int id;

            cout << "INGRESE EL ID DE JUGADOR BUSCADO: "<<endl;
            cin>>id;
            int res = archireg.buscarPorId(id);
            if(res != -1)
            {
                cout<< "JUGADOR ENCONTRADO: "<<endl;
                reg = archireg.leerRegistro(res);
                reg.mostrar();
                system("pause");
            }
            else
            {
                cout<< "JUGADOR NO ENCONTRADO"<<endl;
                system("pause");
                break;
            }

            break;
        }

        case 4:
        {
            ArchivoJugadores archireg;
            Jugador reg;
            int id;

            cout<< "INGRESE ID DEL JUGADOR A MODIFICAR:"<<endl;
            cin>>id;

            int pos = archireg.buscarPorId(id);
            if(pos != -1)
            {
                reg = archireg.leerRegistro(pos);

                system("cls");
                cout<< "DATOS ACTUALES: "<<endl;
                reg.mostrar();
                system("pause");

                reg.cargar(1);
                bool res = archireg.modificaRegistro(reg,pos);

                if(res)
                {
                    system("cls");
                    cout<< "REGISTRO MODIFICADO CORRECTAMENTE"<<endl;
                    system("pause");
                    break;
                }
                else
                {
                    system("cls");
                    cout<< "ERROR AL MODIFICAR EL ARCHIVO"<<endl;
                    system("pause");
                }
            }
            else
            {
                system("cls");
                cout<<"NO SE ENCONTRO REGISTRO CON ESE ID."<<endl;
                system("pause");
            }
            break;
        }
        case 5:
        {
            system("cls");
            ArchivoJugadores archireg;
            ArchivoContratos archicon;
            Jugador jug;

            cout<<"INGRESE EL ID A DAR DE BAJA"<<endl;
            int id;
            cin>>id;

            int posjug = archireg.buscarPorId(id);

            if(posjug == -1)
            {
                system("cls");
                cout<< "NO SE ENCONTRO JUGADOR CON ESE ID"<<endl;
                system("pause");
                break;
            }

            jug = archireg.leerRegistro(posjug);

            if( archireg.bajaLogica(id))
            {
                system("cls");
                cout<< "DADO DE BAJA CORRECTAMENTE"<<endl;
                system("pause");
            bool res = archicon.bajaLogica(jug.getIdContrato());
                if(!res)
                {
                system("cls");
                cout<< "NO SE PUDO DAR DE BAJA EL CONTRATO O NO EXISTE"<<endl;
                system("pause");
                }
            }
            else
            {
                system("cls");
                cout<< "ERROR AL DAR DE BAJA"<<endl;
                system("pause");
            }

        }
        break;
        case 0:
            return;

        default:
            system("cls");
            cout<<"OPCION INVALIDA, INTENTE NUEVAMENTE. \n";
            system("pause");
            break;
        }
    }
    while(opc!=0);
}


void Menu::menuClubes()
{
    ArchivoClubes archireg;
    int opc;
    do
    {
        system("cls");
        cout<<"------------------- MENU CLUBES -------------------"<<endl;
        cout<<"1.CARGAR CLUB"<<endl;
        cout<<"2.MOSTRAR CLUBES"<<endl;
        cout<<"3.BUSCAR CLUB POR ID"<<endl;
        cout<<"4.BUSCAR CLUB POR NOMBRE"<<endl;
        cout<<"5.MODIFICAR CLUB"<<endl;
        cout<<"6.DAR DE BAJA CLUB"<<endl;
        cout<<"0.VOLVER"<<endl;
        cout<<"---------------------------------------------------"<<endl;
        cout<<"INGRESE UNA OPCION:"<<endl;
        cin>>opc;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
            opc = -1;
        }

        switch(opc)
        {
        case 1:
        {
            system("cls");
            Club reg;
            reg.cargar(false);
            int pos = archireg.buscarXId(reg.getIDClub());
            if(pos != -1)
            {
                system("cls");
                cout<< "YA EXISTE CLUB CON ESE ID."<<endl;
                system("pause");
                break;
            }
            if(archireg.guardarRegistro(reg))
            {
                system("cls");
                cout<< "REGISTRO GUARDADO CORRECTAMENTE"<<endl;
                system("pause");
            }
            else
            {
                system("cls");
                cout<< "ERROR AL CARGAR EL REGISTRO"<<endl;
                system("pause");
            }
            break;
        }
        case 2:
        {
            Club reg;
            system("cls");
            int cant = archireg.contarRegistro();

            if(cant == 0)
            {
                system("cls");
                cout<< "ARCHIVO DE CLUBES VACIO"<<endl;

            }
            for(int i=0; i<cant; i++)
            {
                reg = archireg.leerRegistro(i);
                if(reg.getEstado())
                {
                    reg.mostrar();
                    cout<<endl;
                }
            }
            system("pause");
            break;
        }

        case 3:
        {
            Club reg;
            cout<< "INGRESE EL ID SOLICITADO."<<endl;
            int id;
            cin>>id;
            int res = archireg.buscarXId(id);
            if(res != -1)
            {
                reg = archireg.leerRegistro(res);
                system("cls");
                cout<< "CLUB ENCONTRADO: "<<endl;
                reg.mostrar();
                system("pause");
            }
            else
            {
                system("cls");
                cout<< "CLUB NO ENCONTRADO."<<endl;
                system("pause");
            }
            break;
        }

        case 4:
            {

        system("cls");

        cin.ignore();

        char nom[50];
        cout<< "INGRESE EL NOMBRE DEL CLUB: ";
        cin.getline(nom,50);

        ArchivoClubes archiclu;
        Club regclu;

        int cantclu = archiclu.contarRegistro();
        bool encontrado = false;

        for(int i = 0; i < cantclu; i++)
        {
            regclu = archiclu.leerRegistro(i);

            if(strcmp(regclu.getNombre(),nom) == 0)
            {
                cout<< "EQUIPO ENCONTRADO:"<<endl;
                regclu.mostrar();
                encontrado = true;
            }
        }

        if(!encontrado)
        {
            cout<< "NO SE ENCONTRO CLUB CON ESE NOMBRE. REVISE MAYUSCULAS"<<endl;
        }

        system("pause");
        break;



            }

        case 5:
        {
            cout<< "INGRESE EL ID A MODIFICAR"<<endl;
            int id;
            cin>>id;
            int pos = archireg.buscarXId(id);
            Club reg;

            if(pos != -1)
            {
                reg = archireg.leerRegistro(pos);
                system("cls");
                cout<< "DATOS ACTUALES: "<<endl;
                reg.mostrar();
                system("pause");

                system("cls");
                reg.cargar(true);
                bool res = archireg.modificarRegistro(reg,pos);

                if(res)
                {
                    system("cls");
                    cout<< "REGISTRO MODIFICADO CORRECTAMENTE"<<endl;
                    system("pause");
                }
                else
                {
                    system("cls");
                    cout<< "ERROR AL MODIFICAR EL REGISTRO"<<endl;
                    system("pause");
                }

            }
            else
            {
                system("cls");
                cout<< "NO EXISTE CLUB CON ESE ID"<<endl;
                system("pause");
            }
            break;
        }
        case 6:
        {
            system("cls");
            cout<<"INGRESE EL ID A DAR DE BAJA"<<endl;
            int id;
            cin>>id;
            if(archireg.bajaLogica(id))
            {
                system("cls");
                cout<< "CLUB DADO DE BAJA CORRECTAMENTE"<<endl;
                system("pause");
            }
            else
            {
                system("cls");
                cout<< "ERROR AL DAR DE BAJA EL CLUB"<<endl;
                system("pause");
            }
            break;
        }

        case 0:
            return;

        default:
            system("cls");
            cout<<"OPCION INVALIDA, INTENTE NUEVAMENTE. \n";
            system("pause");
            break;
        }
    }
    while(opc!=0);
}

void Menu::menuContratos()
{
    ArchivoContratos archireg;
    int opc;
    do
    {
        system("cls");
        cout<<"------------------- MENU CONTRATOS -------------------"<<endl;
        cout<<"1.CARGAR CONTRATO"<<endl;
        cout<<"2.MOSTRAR CONTRATOS"<<endl;
        cout<<"3.BUSCAR CONTRATO"<<endl;
        cout<<"4.MODIFICAR CONTRATO"<<endl;
        cout<<"5.DAR DE BAJA CONTRATO"<<endl;
        cout<<"0.VOLVER"<<endl;
        cout<<"---------------------------------------------------"<<endl;
        cout<<"INGRESE UNA OPCION:"<<endl;
        cin>>opc;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
            opc = -1;
        }

        switch(opc)
        {
        case 1:
        {
            system("cls");
            Contrato reg;
            Jugador jugreg;
            ArchivoJugadores archijug;
            ArchivoClubes archiclub;

            reg.cargar(false);

            int pos = archireg.buscarPorId(reg.getIdContrato());

            if(pos != -1)
            {
                system("cls");
                cout<< "YA EXISTE CONTRATO CON ESE ID"<<endl;
                system("pause");
                break;
            }

            int posjugador = archijug.buscarPorId(reg.getIdJugador());

            if(posjugador == -1)
            {
                system("cls");
                cout<< "JUGADOR CON ESE ID INEXISTENTE"<<endl;
                system("pause");
                break;
            }

            jugreg = archijug.leerRegistro(posjugador);
            if(!jugreg.getEstado())
            {
                system("cls");
                cout<< "JUGADOR INACTIVO"<<endl;
                system("pause");
                break;
            }

            if(!archiclub.estaActivo(reg.getIdClub()))
            {
                system("cls");
                cout<< "CLUB INACTIVO O INEXISTENTE"<<endl;
                system("pause");
                break;
            }

            if(archireg.guardarRegistro(reg))
            {
                system("cls");
                bool baja;
                int idant = jugreg.getIdContrato();

                if(idant == -1)
                {
                    baja = true;
                }
                else
                {
                    baja = archireg.bajaLogica(idant);
                }


                jugreg.setIdClub(reg.getIdClub());
                jugreg.setIdContrato(reg.getIdContrato());
                bool res = archijug.modificaRegistro(jugreg,posjugador);

                if(res && baja)
                {
                    cout<< "CONTRATO GUARDADO CORRECTAMENTE"<<endl;
                    system("pause");
                }
                else
                {
                    cout<< "ERROR AL MODIFICAR EL REGISTRO DE JUGADOR EN EL ARCHIVO O AL DAR DE BAJA EL CONTRATO ANTERIOR."<<endl;
                    system("pause");
                }
            }
            else
            {
                system("cls");
                cout<<"ERROR AL CARGAR EL CONTRATO"<<endl;
                system("pause");
            }

            break;
        }

        case 2:
        {
            system("cls");
            Contrato reg;
            int cant = archireg.contarRegistros();

            if(cant ==0)
            {
                system("cls");
                cout<< "ARCHIVO DE CONTRATOS VACIO"<<endl;
                system("pause");
                break;
            }
            for(int i=0; i<cant; i++)
            {
                reg = archireg.leerRegistro(i);
                if(reg.getEstado())
                {
                    reg.mostrar();
                }
            }
            system("pause");
            break;
        }

        case 3:
        {
            Contrato reg;
            system("cls");
            int id;
            cout<<"INGRESE EL ID DEL CONTRATO BUSCADO"<<endl;
            cin>>id;
            int pos = archireg.buscarPorId(id);
            if( pos != -1)
            {
                reg = archireg.leerRegistro(pos);
                reg.mostrar();
                system("pause");
            }
            else
            {
                system("cls");
                cout<<"NO SE ENCONTRO CONTRATO CON ESE ID "<<endl;
                system("pause");
            }
            break;
        }

        case 4:
        {
            system("cls");
            cout<< "INGRESE EL ID A MODIFICAR"<<endl;
            int id;
            cin>>id;
            int pos = archireg.buscarPorId(id);
            Contrato reg;

            if(pos != -1)
            {
                reg = archireg.leerRegistro(pos);

                if(!reg.getEstado())
                {
                    system("cls");
                    cout<< "CONTRATO DADO DE BAJA"<<endl;
                    system("pause");
                    break;
                }

                system("cls");
                cout<< "DATOS ACTUALES: "<<endl;
                reg.mostrar();
                system("pause");

                system("cls");
                reg.cargar(true);
                bool res = archireg.modificarRegistro(reg,pos);

                if(res)
                {
                    system("cls");
                    cout<< "REGISTRO MODIFICADO CORRECTAMENTE"<<endl;
                    system("pause");
                }
                else
                {
                    system("cls");
                    cout<< "ERROR AL MODIFICAR EL REGISTRO"<<endl;
                    system("pause");
                }

            }
            else
            {
                system("cls");
                cout<< "NO SE ENCONTRO CONTRATO CON ESE ID"<<endl;
                system("pause");
            }
            break;




        }

        case 5:
        {
            Contrato reg;
            Jugador jugreg;
            ArchivoJugadores archijug;

            system("cls");
            int id;
            cout<<"INGRESE EL ID DEL CONTRATO A DAR DE BAJA"<<endl;
            cin>>id;

            int pos = archireg.buscarPorId(id);
            if(pos == -1)
            {
                system("cls");
                cout<< "NO SE ENCONTRO CONTRATO CON ESE ID"<<endl;
                system("pause");
                break;
            }

            reg = archireg.leerRegistro(pos);

            if(!archireg.bajaLogica(id))
            {
                system("cls");
                cout<< "ERROR AL DAR DE BAJA"<<endl;
                system("pause");
                break;
            }

            system("cls");
            int posjug = archijug.buscarPorId(reg.getIdJugador());

            if(posjug != -1)
            {
                jugreg = archijug.leerRegistro(posjug);

                if(jugreg.getIdContrato() == reg.getIdContrato())
                {
                    jugreg.setIdClub(-1);
                    jugreg.setIdContrato(-1);

                    if(!archijug.modificaRegistro(jugreg, posjug))
                    {
                        cout<< "CONTRATO DADO DE BAJA, PERO ERROR AL ACTUALIZAR EL JUGADOR"<<endl;
                        system("pause");
                        break;
                    }
                }
            }

            cout<< "CONTRATO DADO DE BAJA CORRECTAMENTE"<<endl;
            system("pause");
            break;
        }
        case 0:
            return;

        default:
            system("cls");
            cout<<"OPCION INVALIDA, INTENTE NUEVAMENTE. \n";
            system("pause");
            break;

        }




    }
    while(opc!=0);
}

void Menu::menuCanchas()
{
    int opc;
    do
    {
        system("cls");
        cout<<"------------------- MENU CANCHAS -------------------"<<endl;
        cout<<"1.CARGAR CANCHAS"<<endl;
        cout<<"2.MOSTRAR CANCHAS"<<endl;
        cout<<"3.BUSCAR CANCHAS"<<endl;
        cout<<"4.MODIFICAR CANCHAS"<<endl;
        cout<<"5.DAR DE BAJA CANCHAS"<<endl;
        cout<<"0.VOLVER"<<endl;
        cout<<"---------------------------------------------------"<<endl;
        cout<<"INGRESE UNA OPCION:"<<endl;
        cin>>opc;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
            opc = -1;
        }

        switch(opc)
        {
        case 1:
        {
            system("cls");
            Cancha reg;
            ArchivoCancha archireg;
            ArchivoClubes archiclub;

            reg.cargar(0);
            system("cls");
            int pos = archireg.buscarPorId(reg.getIdCancha());

            if(pos != -1)
            {
                cout<< "YA EXISTE CANCHA CON ESE ID"<<endl;
                system("pause");
                break;
            }

            if(!archiclub.estaActivo(reg.getIdClub()))
            {
                cout<< "CLUB INACTIVO O INEXISTENTE"<<endl;
                system("pause");
                break;
            }
            if(archireg.guardarRegistro(reg))
            {
                cout<< "CANCHA GUARDADA CORRECTAMENTE."<<endl;
            }
            else
            {
                cout<< "ERROR AL CARGAR CANCHA."<<endl;
            }
            system("pause");
            break;
        }

        case 2:
        {
            system("cls");
            Cancha reg;
            ArchivoCancha archireg;

            system("cls");

            int cant = archireg.contarRegistros();
            if(cant == 0)
            {
                cout<<"Archivo de cancha vacio"<<endl;
                system("pause");
                break;
            }

            for(int i=0; i<cant; i++)
            {
                reg = archireg.leerRegistro(i);

                if(reg.getEstado())
                {
                reg.mostrar();
                cout<<endl;
                }
            }

            system("pause");
            break;
        }
        case 3:
        {
            ArchivoCancha archireg;
            Cancha reg;
            int id;

            cout << "INGRESE EL ID DE LA CANCHA A BUSCAR: "<<endl;
            cin>>id;
            int res = archireg.buscarPorId(id);
            if(res != -1)
            {
                cout<< "CANCHA ENCONTRADA: "<<endl;
                reg = archireg.leerRegistro(res);
                reg.mostrar();
                system("pause");
            }
            else
            {
                cout<< "CANCHA NO ENCONTRADA"<<endl;
                system("pause");
                break;
            }

            break;
        }

        case 4:
        {
            ArchivoCancha archireg;
            ArchivoClubes archiclub;
            Cancha reg;

            int id;

            cout<< "INGRESE ID DE LA CANCHA A MODIFICAR:"<<endl;
            cin>>id;

            int pos = archireg.buscarPorId(id);
            if(pos != -1)
            {
                reg = archireg.leerRegistro(pos);


                system("cls");
                cout<< "DATOS ACTUALES: "<<endl;
                reg.mostrar();
                system("pause");

                reg.cargar(1);

                if(!archiclub.estaActivo(reg.getIdClub()))
                {
                    system("cls");
                    cout<< "EL CLUB SE ENCUENTRA INACTIVO"<<endl;
                    system("pause");
                    break;
                }

                bool res = archireg.modificarRegistro(reg,pos);

                if(res)
                {
                    system("cls");
                    cout<< "REGISTRO MODIFICADO CORRECTAMENTE"<<endl;
                    system("pause");
                    break;
                }
                else
                {
                    system("cls");
                    cout<< "ERROR AL MODIFICAR EL ARCHIVO"<<endl;
                    system("pause");
                }
            }
            else
            {
                system("cls");
                cout<<"NO SE ENCONTRO REGISTRO CON ESE ID."<<endl;
                system("pause");
            }
            break;
        }
        case 5:
        {

            ArchivoCancha archireg;

            cout<<"INGRESE EL ID A DAR DE BAJA"<<endl;
            int id;
            cin>>id;
            if( archireg.bajaLogica(id))
            {
                system("cls");
                cout<< "DADO DE BAJA CORRECTAMENTE"<<endl;
                system("pause");
            }
            else
            {
                system("cls");
                cout<< "ERROR AL DAR DE BAJA"<<endl;
                system("pause");
            }

        }
        break;
        case 0:
            return;

        default:
            system("cls");
            cout<<"OPCION INVALIDA, INTENTE NUEVAMENTE. \n";
            system("pause");
            break;
        }


    }
    while(opc!=0);
}

bool Menu::esValido(Partido reg)
{
    ArchivoClubes archiclu;
    ArchivoPartidos archipartido;
    int posL = archiclu.buscarXId(reg.getIdLocal());
    int posV = archiclu.buscarXId(reg.getIdVisitante());

    if(reg.getIdLocal() ==  reg.getIdVisitante())
    {
        system("cls");
        cout<< "ERROR, NO PUEDEN TENER EL MISMO ID EL EQUIPO LOCAL Y EL VISITANTE"<<endl;
        system("pause");
        return false;
    }

    if(reg.getFecha() <= 0)
    {
        system("cls");
        cout<< "ERROR, NUMERO DE FECHA INVALIDO"<<endl;
        system("pause");
        return false;
    }



    if(posL == -1)
    {
        system("cls");
        cout<< "ERROR, NO EXISTE CLUB CON EL ID LOCAL INGRESADO"<<endl;
        system("pause");
        return false;
    }
    if(posV == -1)
    {
        system("cls");
        cout<< "ERROR, NO EXISTE CLUB CON EL ID VISITANTE INGRESADO"<<endl;
        system("pause");
        return false;
    }

     int cantP = archipartido.contarRegistros();
    Partido regArchiPartido;

    for(int i = 0; i < cantP; i++)
    {
        regArchiPartido = archipartido.leerRegistro(i);

        if(regArchiPartido.getIdPartido()==reg.getIdPartido())continue;

        if(regArchiPartido.getFecha() == reg.getFecha() && regArchiPartido.getEstado() != EstadoPartido::BAJA){

        if(reg.getIdLocal() == regArchiPartido.getIdLocal() ||
           reg.getIdLocal() == regArchiPartido.getIdVisitante() ||
           reg.getIdVisitante() == regArchiPartido.getIdLocal() ||
           reg.getIdVisitante() == regArchiPartido.getIdVisitante())
        {
        system("cls");
        cout<< "EL VISITANTE O EL LOCAL YA JUEGAN PARTIDO ESA FECHA"<<endl;
        system("pause");
        return false;
        }
        }

    }


    Club vis, loc;

    loc = archiclu.leerRegistro(posL);
    vis = archiclu.leerRegistro(posV);

    if(!loc.getEstado())
    {
        system("cls");
        cout<< "EQUIPO LOCAL INACTIVO"<<endl;
        system("pause");
        return false;
    }
    if(!vis.getEstado())
    {
        system("cls");
        cout<< "EQUIPO VISITANTE INACTIVO"<<endl;
        system("pause");
        return false;
    }



    return true;
}

void Menu::menuPartidos()
{
    int opc;
    do
    {
        system("cls");
        cout<<"------------------- MENU PARTIDOS -------------------"<<endl;
        cout<<"1.CARGAR PARTIDO"<<endl;
        cout<<"2.MOSTRAR PARTIDO"<<endl;
        cout<<"3.BUSCAR PARTIDO"<<endl;
        cout<<"4.MODIFICAR PARTIDO"<<endl;
        cout<<"5.DAR DE BAJA PARTIDO"<<endl;
        cout<<"0.VOLVER"<<endl;
        cout<<"---------------------------------------------------"<<endl;
        cout<<"INGRESE UNA OPCION:"<<endl;
        cin>>opc;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
            opc = -1;
        }

        switch(opc)
        {
        case 1:
        {
            system("cls");
            Partido reg;
            ArchivoPartidos archireg;


            reg.cargar(0);
            system("cls");

            if(archireg.buscarPorId(reg.getIdPartido()) != -1)
            {
                cout<< "YA EXISTE PARTIDO CON ESE ID"<<endl;
                system("pause");
                break;
            }
            if(!esValido(reg))
            {
                break;
            }

            if(archireg.guardarRegistro(reg))
            {
                cout<< "PARTIDO GUARDADO CORRECTAMENTE."<<endl;
            }
            else
            {
                cout<< "ERROR AL CARGAR PARTIDO."<<endl;
            }
            system("pause");
            break;
        }

        case 2:
        {
            system("cls");
            Partido reg;
            ArchivoPartidos archireg;

            system("cls");

            int cant = archireg.contarRegistros();
            if(cant == 0)
            {
                cout<<"Archivo de partido vacio"<<endl;
                system("pause");
                break;
            }

            for(int i=0; i<cant; i++)
            {
                reg = archireg.leerRegistro(i);
                if(reg.getEstado()==EstadoPartido::JUGADO || reg.getEstado()==EstadoPartido::PENDIENTE)
                {
                    reg.mostrar();
                    cout<<endl;
                }
            }

            system("pause");
            break;
        }
        case 3:
        {
            ArchivoPartidos archireg;
            Partido reg;
            int id;

            system("cls");

            cout << "INGRESE EL ID DEL PARTIDO A BUSCAR: "<<endl;
            cin>>id;
            int res = archireg.buscarPorId(id);
            if(res != -1)
            {
                cout<< "PARTIDO ENCONTRADO: "<<endl;
                reg = archireg.leerRegistro(res);
                reg.mostrar();
                system("pause");
            }
            else
            {
                cout<< "PARTIDO NO ENCONTRADO"<<endl;
                system("pause");
                break;
            }

            break;
        }

        case 4:
        {
            ArchivoPartidos archireg;
            ArchivoGoles archigol;
            Partido reg;
            int id;

            system("cls");

            cout<< "INGRESE ID DEL PARTIDO A MODIFICAR:"<<endl;
            cin>>id;

            int pos = archireg.buscarPorId(id);
            if(pos != -1)
            {
                system("cls");
                reg = archireg.leerRegistro(pos);

                if(reg.getEstado()==EstadoPartido::BAJA)
                {
                    system("cls");
                    cout<< "PARTIDO DADO DE BAJA "<<endl;
                    system("pause");
                    break;
                }

                cout<< "DATOS ACTUALES: "<<endl;
                reg.mostrar();
                system("pause");

                int idl = reg.getIdLocal();
                int idv = reg.getIdVisitante();
                int golesL = archigol.contarGolesActivosXPartido(reg.getIdPartido(),idl);
                int golesV = archigol.contarGolesActivosXPartido(reg.getIdPartido(),idv);

                reg.cargar(1);


                if(reg.getIdLocal() != idl && golesL > 0)
                {
                    system("cls");
                    cout<< "ERROR, PARA CAMBIAR DE EQUIPO TIENE QUE DAR DE BAJA LOS GOLES DEL LOCAL PRIMERO"<<endl;
                    system("pause");
                    break;
                }

                if(reg.getIdVisitante() != idv && golesV > 0)
                {
                    system("cls");
                    cout<< "ERROR, PARA CAMBIAR DE EQUIPO TIENE QUE DAR DE BAJA LOS GOLES DEL VISITANTE PRIMERO"<<endl;
                    system("pause");
                    break;
                }

                if(reg.getCantGolesLocal() < golesL)
                {
                    system("cls");
                    cout<< "LA CANTIDAD DE GOLES DEL LOCAL ES MENOR A LA DEL ARCHIVO GOLES. PRIMERO TIENE QUE DAR DE BAJA LOS GOLES EN EL MENU DE GOLES"<<endl;
                    system("pause");
                    break;
                }

                if(reg.getCantGolesVisita() < golesV)
                {
                    system("cls");
                    cout<< "LA CANTIDAD DE GOLES DEL VISITANTE ES MENOR A LA DEL ARCHIVO GOLES. PRIMERO TIENE QUE DAR DE BAJA LOS GOLES EN EL MENU DE GOLES"<<endl;
                    system("pause");
                    break;
                }

                if(!esValido(reg))
                {
                    break;
                }
                bool res = archireg.modificarRegistro(reg,pos);

                if(res)
                {
                    system("cls");
                    cout<< "REGISTRO MODIFICADO CORRECTAMENTE"<<endl;
                    system("pause");
                }
                else
                {
                    system("cls");
                    cout<< "ERROR AL MODIFICAR EL ARCHIVO"<<endl;
                    system("pause");
                }
            }
            else
            {
                system("cls");
                cout<<"NO SE ENCONTRO REGISTRO CON ESE ID."<<endl;
                system("pause");
            }
            break;
        }
        case 5:
        {

            ArchivoPartidos archireg;
            ArchivoGoles archigol;

            system("cls");

            cout<<"INGRESE EL ID A DAR DE BAJA"<<endl;
            int id;
            cin>>id;
            if( archireg.bajaLogica(id) && archigol.bajaLogicaxPartido(id))
            {
                    system("cls");
                    cout<< "DADO DE BAJA CORRECTAMENTE"<<endl;
                    system("pause");
            }
            else
            {
                system("cls");
                cout<< "ERROR AL DAR DE BAJA"<<endl;
                system("pause");
            }

        }
        break;
        case 0:
            return;
        default:
            system("cls");
            cout<<"OPCION INVALIDA, INTENTE NUEVAMENTE. \n";
            system("pause");
            break;
        }
    }
    while(opc!=0);
}

bool Menu::cargarGoles(int idpartido, int idequipo, int cantGoles)
{
    Gol reg;
    ArchivoGoles archigol;
    ArchivoJugadores jugarchi;

    for(int i=0; i<cantGoles; i++)
    {
        cout<<"GOL #"<<i+1<<" DE "<<cantGoles<<": "<<endl;

        bool valido;
        char seguir;

        do
        {
            valido = true;
            reg.cargar(true);
            reg.setIdPartido(idpartido);
            reg.setIdClub(idequipo);

            if(archigol.buscarPorId(reg.getIdPartido(),reg.getIdJugador(),reg.getMinuto())!= -1)
            {
                cout<< "EL GOL INGRESADO YA ESTABA CARGADO"<<endl;
                system("pause");
                cout<< "DESEA SEGUIR CARGANDO? (Si: s, No: n)"<<endl;
                cin>>seguir;
                if(seguir == 's' || seguir == 'S')
                {
                valido = false;
                continue;
                }else{return false;}

            }

            int posJugador = jugarchi.buscarPorId(reg.getIdJugador());

            if(posJugador==-1)
            {
                cout<< "EL JUGADOR CON ESE ID NO EXISTE"<<endl;
                system("pause");
                cout<< "DESEA SEGUIR CARGANDO? (Si: s, No: n)"<<endl;
                cin>>seguir;
                if(seguir == 's' || seguir == 'S')
                {
                valido = false;
                continue;
                }else{return false;}
            }

            Jugador regjugador = jugarchi.leerRegistro(posJugador);
            if(!regjugador.getEstado())
            {
                cout<< "EL JUGADOR INGRESADO NO SE ENCUENTRA ACTIVO"<<endl;
                system("pause");
                cout<< "DESEA SEGUIR CARGANDO? (Si: s, No: n)"<<endl;
                cin>>seguir;
                if(seguir == 's' || seguir == 'S')
                {
                valido = false;
                continue;
                }else{return false;}
            }

            if(idequipo!=regjugador.getIdClub())
            {
                cout<< "EL JUGADOR INGRESADO NO PERTENECE AL CLUB."<<endl;
                system("pause");
                cout<< "DESEA SEGUIR CARGANDO? (Si: s, No: n)"<<endl;
                cin>>seguir;
                if(seguir == 's' || seguir == 'S')
                {
                valido = false;
                continue;
                }else{return false;}
            }
        }
        while(!valido);

        if(archigol.guardarRegistro(reg))
        {
            system("cls");
            cout<< "GOL CARGADO CORRECTAMENTE. "<<endl;
            system("pause");
        }
        else
        {
            system("cls");
            cout<< "ERROR AL GUARDAR EL GOL. "<<endl;
            system("pause");
            return false;
        }
    }
    return true;
}

void Menu::menuGoles()
{
    int opc;
    ArchivoGoles archigol;
    do
    {
        system("cls");
        cout<<"------------------- MENU GOLES -------------------"<<endl;
        cout<<"1.CARGAR GOL"<<endl;
        cout<<"2.MOSTRAR GOLES"<<endl;
        cout<<"3.BUSCAR GOL"<<endl;
        cout<<"4.MODIFICAR GOL"<<endl;
        cout<<"5.DAR DE BAJA GOL"<<endl;
        cout<<"0.VOLVER"<<endl;
        cout<<"---------------------------------------------------"<<endl;
        cout<<"INGRESE UNA OPCION:"<<endl;
        cin>>opc;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
            opc = -1;
        }

        switch(opc)
        {
        case 1:
        {
            ArchivoPartidos partarchi;
            Partido regPartido;

            system("cls");

            int cant = partarchi.contarRegistros();
            if(cant == 0)
            {
                cout<< "ARCHIVO DE PARTIDOS VACIO. PRIMERO DEBE CARGAR LOS PARTIDOS"<<endl;
                system("pause");
                break;
            }
            int idp;

            cout<< "INGRESE EL ID DEL PARTIDO: "<<endl;
            cin>>idp;

            int posPartido = partarchi.buscarPorId(idp);

            if(posPartido == -1)
            {
                cout<< "EL PARTIDO CON ESE ID NO EXISTE"<<endl;
                system("pause");
                break;
            }

            regPartido = partarchi.leerRegistro(posPartido);

            if(regPartido.getEstado() == EstadoPartido::PENDIENTE)
            {
                cout<< "EL PARTIDO NO SE JUGO TODAVIA"<<endl;
                system("pause");
                break;
            }
            else if(regPartido.getEstado() == EstadoPartido::BAJA)
            {
                cout<< "EL PARTIDO ESTA DADO DE BAJA"<<endl;
                system("pause");
                break;
            }

            cout<< "GOLES DEL LOCAL: "<<endl;
            int golesTotalesL = regPartido.getCantGolesLocal();
            int golesActivosL = archigol.contarGolesActivosXPartido(idp, regPartido.getIdLocal());
            int faltantesL = golesTotalesL - golesActivosL;

            if( faltantesL > 0)
            {
                if(cargarGoles(idp,regPartido.getIdLocal(),faltantesL))
                {
                    system("cls");
                    cout<< "GOLES FALTANTES DEL LOCAL CARGADOS CORRECTAMENTE."<<endl;
                    system("pause");
                }
                else
                {
                    system("cls");
                    cout<< "QUEDARON GOLES SIN CARGAR DEL EQUIPO LOCAL."<<endl;
                    system("pause");
                }
            }
            else
            {
                system("cls");
                cout<< "NO HAY GOLES PARA CARGAR DEL EQUIPO LOCAL."<<endl;
                system("pause");
            }

            system("cls");
            cout<< "GOLES DEL VISITANTE: "<<endl;
            int golesTotalesV = regPartido.getCantGolesVisita();
            int golesActivosV = archigol.contarGolesActivosXPartido(idp,regPartido.getIdVisitante());
            int faltantesV = golesTotalesV - golesActivosV;

            if(faltantesV > 0 )
            {
                if(cargarGoles(idp,regPartido.getIdVisitante(),faltantesV))
                {
                    system("cls");
                    cout<< "GOLES FALTANTES DEL VISITANTE CARGADOS CORRECTAMENTE."<<endl;
                    system("pause");

                }
                else
                {
                    system("cls");
                    cout<< "QUEDARON GOLES SIN CARGAR DEL EQUIPO VISITANTE."<<endl;
                    system("pause");
                }
            }
            else
            {
                system("cls");
                cout<< "NO HAY GOLES DEL VISITANTE PARA CARGAR."<<endl;
                system("pause");
            }
            break;
        }


        case 2:
        {
            int cant = archigol.contarRegistros();
            if(cant == 0)
            {
                system("cls");
                cout<< "ARCHIVO DE GOLES VACIO"<<endl;
                system("pause");
                break;
            }

            Gol reg;
            system("cls");
            for(int i=0; i<cant; i++)
            {
                reg = archigol.leerRegistro(i);

                if(reg.getEstado())
                {
                    reg.mostrar();
                }
            }
            system("pause");
            break;
        }
        case 3:
        {
            int idp, idj, minu;

            cout << "INGRESE ID DEL PARTIDO: "<<endl;
            cin>>idp;
            cout<< "INGRESE ID DEL JUGADOR: "<<endl;
            cin>>idj;
            cout<< "INGRESE MINUTO DEL GOL: "<<endl;
            cin>>minu;

            int pos = archigol.buscarPorId(idp,idj,minu);
            if( pos == -1)
            {
                system("cls");
                cout<<"GOL INEXISTENTE"<<endl;
                system("pause");
            }
            else
            {
                system("cls");
                Gol reg = archigol.leerRegistro(pos);
                reg.mostrar();
                system("pause");
            }
            break;
        }
        case 4:
        {
            int idp, idj, minu;
            system("cls");
            cout << "INGRESE ID DEL PARTIDO: "<<endl;
            cin>>idp;
            cout<< "INGRESE ID DEL JUGADOR: "<<endl;
            cin>>idj;
            cout<< "INGRESE MINUTO DEL GOL: "<<endl;
            cin>>minu;

            Gol reg;

            int pos = archigol.buscarPorId(idp,idj,minu);

            if(pos != -1)
            {
                system("cls");
                reg = archigol.leerRegistro(pos);

                cout<< "DATOS ACTUALES: "<<endl;
                reg.mostrar();

                system("pause");
                cout<<endl;
                cout<< "NUEVO REGISTRO: "<<endl;
                reg.cargar(true);

                if(reg.getIdJugador()!=idj)
                {
                    ArchivoJugadores archijug;
                    Jugador regjug;

                    int posjug = archijug.buscarPorId(reg.getIdJugador());
                    if (posjug == -1)
                    {
                        system("cls");
                        cout<< "JUGADOR INGRESADO INEXISTENTE"<<endl;
                        system("pause");
                        break;
                    }
                    regjug = archijug.leerRegistro(posjug);

                    if(!regjug.getEstado())
                    {
                        system("cls");
                        cout<< "EL JUGADOR INGRESADO ESTA INACTIVO"<<endl;
                        system("pause");
                        break;
                    }

                    if (regjug.getIdClub() != reg.getIdClub())
                    {
                        system("cls");
                        cout<< "EL JUGADOR INGRESADO NO PERTENECE AL CLUB QUE HIZO EL GOL"<<endl;
                        system("pause");
                        break;
                    }
                }

                int posRep = archigol.buscarPorId(reg.getIdPartido(), reg.getIdJugador(),reg.getMinuto());

                if(posRep != -1 && posRep != pos)
                {
                    system("cls");
                    cout<< "ERROR EL GOL NUEVO YA ESTABA INGRESADO."<<endl;
                    system("pause");
                    break;
                }


                if(archigol.modificarRegistro(reg,pos))
                {
                    system("cls");
                    cout<< "REGISTRO MODIFICADO CORRECTAMENTE"<<endl;
                    system("pause");
                }
                else
                {
                    system("cls");
                    cout<< "ERROR AL MODIFICAR EL ARCHIVO"<<endl;
                    system("pause");
                }
            }
            else
            {
                system("cls");
                cout<< "NO SE ENCONTRO GOL CON ESAS CARACTERISTICAS"<<endl;
                system("pause");
            }

            break;
        }
        case 5:
        {
            system("cls");

            int idp, idj, minu;

            cout << "INGRESE ID DEL PARTIDO: "<<endl;
            cin>>idp;
            cout<< "INGRESE ID DEL JUGADOR: "<<endl;
            cin>>idj;
            cout<< "INGRESE MINUTO DEL GOL: "<<endl;
            cin>>minu;

            if(archigol.bajaLogica(idp,idj,minu))
            {
                system("cls");
                cout<< "GOL DADO DE BAJA CORRECTAMENTE"<<endl;
                system("pause");
            }
            else
            {
                system("cls");
                cout<< "ERROR AL DAR DE BAJA EL GOL EN EL ARCHIVO O GOL INEXISTENTE."<<endl;
                system("pause");
            }
            break;

        }
        case 0:
            return;
        default:
            system("cls");
            cout<<"OPCION INVALIDA, INTENTE NUEVAMENTE. \n";
            system("pause");
            break;
        }
    }
    while(opc!=0);
}

void Menu::menuReportes()
{
    int opc;
    do
    {
        system("cls");
        cout<<"------------------- MENU REPORTES -------------------"<<endl;
        cout<<"1.MAXIMO GOLEADOR Y TOP"<<endl;
        cout<<"2.CLUB CON MAS GOLES"<<endl;
        cout<<"3.PARTIDOS DE UN CLUB"<<endl;
        cout<<"4.CONTRATO MAS CARO POR SALARIO Y TRANSFERENCIA"<<endl;
        cout<<"5.JUGADORES POR POSICION"<<endl;
        cout<<"6.LISTAR CLUBES ORDENADOS POR NOMBRE"<<endl;
        cout<<"7.JUGADORES POR EDAD"<<endl;
        cout<<"0.VOLVER"<<endl;
        cout<<"---------------------------------------------------"<<endl;
        cout<<"INGRESE UNA OPCION:"<<endl;
        cin>>opc;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000,'\n');
            opc = -1;
        }

    switch(opc)
        {
        case 1:
            {

    system("cls");
    ArchivoGoles archGol;
    ArchivoJugadores archJug;

    int cantGoles = archGol.contarRegistros();

    if(cantGoles == 0)
    {
        cout << "NO HAY GOLES CARGADOS" << endl;
        system("pause");
        break;
    }

    int idsJugadores[1000];
    int golesJugador[1000];

    int cantidadJugadores = 0;

    for(int i=0; i<cantGoles; i++)
    {
        Gol reg = archGol.leerRegistro(i);

        if(!reg.getEstado()) continue;

        int id = reg.getIdJugador();

        bool encontrado = false;

        for(int j=0; j<cantidadJugadores; j++)
        {
            if(idsJugadores[j] == id)
            {
                golesJugador[j]++;
                encontrado = true;
                break;
            }
        }

        if(!encontrado)
        {
            idsJugadores[cantidadJugadores] = id;
            golesJugador[cantidadJugadores] = 1;
            cantidadJugadores++;
        }
    }

       if(cantidadJugadores == 0)
    {
        cout << "NO HAY GOLES ACTIVOS" << endl;
        system("pause");
        break;
    }

    const int TOP = 5;
    int topIds[TOP];
    int topGoles[TOP];
    int cantTop = 0;

    for(int k=0; k<TOP && k<cantidadJugadores; k++)
    {
        int posMax = 0;
        for(int i=1; i<cantidadJugadores; i++)
        {
            if(golesJugador[i] > golesJugador[posMax])
            {
                posMax = i;
            }
        }
        topIds[k] = idsJugadores[posMax];
        topGoles[k] = golesJugador[posMax];
        golesJugador[posMax] = -1;
        cantTop++;
    }


    for(int k=0; k<cantTop; k++)
    {
        int pos = archJug.buscarPorId(topIds[k]);
        if(pos != -1)
        {
            Jugador jug = archJug.leerRegistro(pos);
            if(k == 0) cout << "MAXIMO GOLEADOR" << endl << "---------------" << endl;
            if(k == 1) cout << endl << "TOP GOLEADORES" << endl << "--------------" << endl;
            cout << k+1 << ". " << jug.getNombre() << " " << jug.getApellido()
                 << " - " << topGoles[k] << " goles" << endl;
        }
    }

    system("pause");
    break;
}

    case 2:{
     ArchivoGoles archGol;
    ArchivoClubes archClub;

    system("cls");
    int cantGoles = archGol.contarRegistros();

    if(cantGoles == 0)
    {
        cout << "NO HAY GOLES CARGADOS" << endl;
        system("pause");
        break;
    }

    int idsClubes[100];
    int golesClub[100];

    int cantidadClubes = 0;

    for(int i = 0; i < cantGoles; i++)
    {
        Gol reg = archGol.leerRegistro(i);

        if(!reg.getEstado()) continue;

        int idClub = reg.getIdClub();

        bool encontrado = false;

        for(int j = 0; j < cantidadClubes; j++)
        {
            if(idsClubes[j] == idClub)
            {
                golesClub[j]++;
                encontrado = true;
                break;
            }
        }

        if(!encontrado)
        {
            idsClubes[cantidadClubes] = idClub;
            golesClub[cantidadClubes] = 1;
            cantidadClubes++;
        }
    }

    int posMax = 0;

    if(cantidadClubes == 0)
    {
        system("cls");
        cout<< "NO HAY GOLES ACTIVOS EN EL ARCHIVO"<<endl;
        system("pause");
        break;
    }

    for(int i = 1; i < cantidadClubes; i++)
    {
        if(golesClub[i] > golesClub[posMax])
        {
            posMax = i;
        }
    }

    int idClubMax = idsClubes[posMax];
    int cantidadMaxima = golesClub[posMax];

    int posClub = archClub.buscarXId(idClubMax);

    if(posClub != -1)
    {
        Club club = archClub.leerRegistro(posClub);

        cout << "CLUB CON MAS GOLES" << endl;
        cout << "-------------------" << endl;

        club.mostrar();

        cout << "GOLES CONVERTIDOS: " << cantidadMaxima << endl;
    }

    system("pause");
    break;
    }

    case 3:
        {
            system("cls");
            ArchivoClubes archiclu;

            int id;

            cout<< "INGRESE EL ID DEL CLUB"<<endl;
            cin>>id;

            int posClub = archiclu.buscarXId(id);

            if(posClub == -1)
            {
                system("cls");
                cout<< "NO SE ENCONTRO CLUB CON ESE ID"<<endl;
                system("pause");
                break;
            }


            ArchivoPartidos archipart;
            Partido regPart;
            Club regClub;
            regClub = archiclu.leerRegistro(posClub);

            int cantP = archipart.contarRegistros();
            int contPxC =0;

            cout<< "PARTIDOS DE "<<regClub.getNombre()<<": "<<endl;

            for(int i = 0; i < cantP; i++)
            {
                regPart = archipart.leerRegistro(i);

                if(regPart.getIdLocal() == id || regPart.getIdVisitante() == id)
                {
                    if(regPart.getEstado() != EstadoPartido::BAJA)
                    {
                        regPart.mostrar();
                        cout<<endl;
                        contPxC++;
                    }
                }
            }

            if(contPxC == 0)
            {
                cout<< "NO HAY PARTIDOS CARGADOS PARA "<<regClub.getNombre()<<endl;
            }
            system("pause");

            break;
        }

    case 4:
        {
        system("cls");
        ArchivoContratos archiCon;
        Contrato regCon;


        int cantCon = archiCon.contarRegistros();

        if(cantCon == 0)
        {
            cout<< "NO HAY CONTRATOS CARGADOS EN EL SISTEMA"<<endl;
            system("pause");
            break;
        }

        bool hayActivo = false;

        Contrato maxCon;
        Contrato maxTran;

        for(int i = 0; i < cantCon; i++)
        {
            regCon = archiCon.leerRegistro(i);
            if(regCon.getSalarioMensual() > maxCon.getSalarioMensual() && regCon.getEstado())
            {
                maxCon = regCon;
                hayActivo = true;
            }
            if(regCon.getMontoTransferencia() > maxTran.getMontoTransferencia() && regCon.getEstado())
            {
                maxTran = regCon;
                hayActivo = true;
            }
        }

        system("cls");
        if(!hayActivo)
        {
            cout<< "NO HAY CONTRATOS ACTIVOS CARGADOS EN EL SISTEMA"<<endl;
            system("pause");
            break;
        }


        cout<< "EL CONTRATO CON EL SALARIO MENSUAL MAS CARO ES: "<<endl;
        maxCon.mostrar();
        cout<<endl;
        cout<< "EL CONTRATO CON LA TRANSFERENCIA MAS CARA ES: "<<endl;
        maxTran.mostrar();

        system("pause");

        break;
        }

    case 5:{

        system("cls");

        ArchivoJugadores archiJug;

        cout<< "INGRESE LA POSICION DE JUEGO" <<endl;
        Jugador aux;
        aux.cargarPosicion();

        int cantJug = archiJug.contarRegistros();
        int cont=0;

        Jugador regJug;

        system("cls");
        cout<< "JUGADORES EN LA POSICION DE ";
        aux.mostrarPosicion();

        for(int i = 0; i < cantJug; i++)
        {
            regJug = archiJug.leerRegistro(i);

            if(regJug.getPosicion() == aux.getPosicion() && regJug.getEstado())
            {
                regJug.mostrar();
                cont++;
            }
        }

        if(cont == 0)
        {
        system("cls");
        cout<< "NO HAY JUGADORES EN LA POSICION DE " <<endl;
        aux.mostrarPosicion();
        }
        system("pause");
        break;
        }

    case 6:
        {
        ArchivoClubes archiclu;
        int cantAct = archiclu.contarActivos();
        int cantTot = archiclu.contarRegistro();

        system("cls");

        if(cantAct == 0)
        {
            cout<< "NO HAY CLUBES ACTIVOS EN EL ARCHIVO"<<endl;
            system("pause");
            break;
        }

        Club* vec = new Club[cantAct];
        Club regClu;
        int j=0;

        for (int i = 0; i < cantTot; i++)
        {
            regClu = archiclu.leerRegistro(i);

            if(regClu.getEstado())
            {
                vec[j] = regClu;
                j++;
            }
        }

        Club aux;

        for(int i = 0; i < cantAct; i++)
        {

            for(int j = i+1; j < cantAct; j++)
            {
                if(strcmp(vec[i].getNombre(),vec[j].getNombre()) > 0)
                {
                    aux = vec[i];
                    vec[i] = vec[j];
                    vec[j] = aux;
                }
            }
        }

        cout<< "**************************************************"<<endl;
        cout<< "CLUBES ORDENADOS ALFABETICAMENTE POR NOMBRE: "<<endl;
        cout<< "**************************************************"<<endl;

        for(int i=0; i< cantAct; i++)
        {
            cout<< "#"<<i+1<<" ";
            vec[i].mostrar();
            cout<<endl;
        }
        system("pause");

        delete [] vec;
        break;
        }

    case 7:
        {
        system("cls");

        ArchivoJugadores archijug;
        Jugador regJug;

        int cantTot = archijug.contarRegistros();
        int cantAct = 0;

        for(int i = 0; i < cantTot; i++)
        {
            regJug = archijug.leerRegistro(i);

            if(regJug.getEstado()) cantAct++;
        }

        if(cantAct == 0)
        {
            system("cls");
            cout<< "NO SE ENCUENTRAN JUGADORES ACTIVOS EN EL ARCHIVO"<<endl;
            system("pause");
            break;
        }

        Jugador* vec = new Jugador[cantAct];
        int j = 0;

        for(int i=0;i<cantTot;i++)
        {
            regJug = archijug.leerRegistro(i);
            if(regJug.getEstado())
            {
                vec[j] = regJug;
                j++;
            }
        }

        Jugador aux;

        for(int i = 0; i < cantAct; i++)
        {

            for(int j = i+1; j < cantAct; j++)
            {
                if(vec[j].getFechaNacimiento() > vec[i].getFechaNacimiento())
                {
                    aux = vec[i];
                    vec[i] = vec[j];
                    vec[j] = aux;
                }
            }
        }

        cout<< "**************************************************"<<endl;
        cout<< "JUGADORES ORDENADOS POR EDAD DE MENOR A MAYOR: "<<endl;
        cout<< "**************************************************"<<endl;

            for(int i=0;i<cantAct;i++)
            {
                cout<< "#"<<i+1<<": ";
                vec[i].mostrar();
                cout<<endl;
            }
            delete[] vec;
            system("pause");
            break;
        }

    case 0:
        return;
        default:
            system("cls");
            cout<<"OPCION INVALIDA, INTENTE NUEVAMENTE. \n";
            system("pause");
            break;
        }
    }
    while(opc!=0);
}

void Menu::ejecutar()
{
    menuPrincipal();
}





