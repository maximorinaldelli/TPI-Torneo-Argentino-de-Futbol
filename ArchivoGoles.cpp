#include <cstring>
#include <iostream>
#include "ArchivoGoles.h"

ArchivoGoles::ArchivoGoles(const char* nom)
{
    strcpy(_nombreArchivo,nom);
}
bool ArchivoGoles::guardarRegistro(Gol reg)
{
    FILE *pFile = fopen(_nombreArchivo,"ab");

    if(pFile==nullptr)
    {
        return false;
    }

    bool resultado = fwrite(&reg,sizeof(Gol),1,pFile);
    fclose(pFile);
    return resultado;

}
bool ArchivoGoles::modificarRegistro(Gol reg, int pos)
{
    FILE *pFile = fopen(_nombreArchivo,"rb+");
    if (pFile==nullptr)
    {
        return false;
    }
    fseek(pFile,sizeof(Gol)*pos,SEEK_SET);
    bool res = fwrite(&reg,sizeof(Gol),1,pFile);
    fclose(pFile);
    return res;

}
Gol ArchivoGoles::leerRegistro(int pos)
{
    FILE *pFile = fopen(_nombreArchivo,"rb");
    Gol reg;

    if(pFile==nullptr)
    {
     return reg;
    }

    fseek(pFile,sizeof(Gol)*pos,SEEK_SET);
    fread(&reg,sizeof(Gol),1,pFile);
    fclose(pFile);
    return reg;


}
int ArchivoGoles::buscarPorId(int idp, int idj, int minu)
{
    Gol reg;
    int cant = contarRegistros();

    for (int i=0;i<cant;i++){
        reg = leerRegistro(i);

        if(reg.getIdPartido() == idp &&
           reg.getIdJugador() == idj &&
           reg.getMinuto() == minu   &&
           reg.getEstado())
        {

            return i;
        }
        }

    return -1;
}
int ArchivoGoles::contarRegistros()
{
    FILE *pFile = fopen(_nombreArchivo,"rb");
    if(pFile==nullptr)return 0;

    fseek(pFile,0,SEEK_END);

    int cant = ftell(pFile) / sizeof(Gol);

    fclose(pFile);
    return cant;

}

int ArchivoGoles::contarGolesActivosXPartido(int idpartido, int idequipo)
{
    int cantreg = contarRegistros();
    int contGolesPartido = 0;
    Gol regGol;

    for(int i=0; i<cantreg;i++)
    {
        regGol = leerRegistro(i);

        if(regGol.getIdPartido() == idpartido)
        {
            if(regGol.getIdClub()== idequipo)
            {
            if(regGol.getEstado()){
            contGolesPartido++;
            }
            }
        }
    }
    return contGolesPartido;
}

bool ArchivoGoles::bajaLogica(int idp, int idj, int minu)
{
    int pos = buscarPorId(idp,idj,minu);
    Gol reg;

    if (pos == -1)
    {
        return false;
    }

    reg = leerRegistro(pos);
    reg.setEstado(false);
    bool res = modificarRegistro(reg,pos);
    return res;
}

bool ArchivoGoles::bajaLogicaxPartido(int idp)
{
    int cantGoles = contarRegistros();

    Gol reg;

    for(int i=0; i < cantGoles; i++)
    {
        reg = leerRegistro(i);
        if(reg.getIdPartido() == idp && reg.getEstado())
        {
            reg.setEstado(false);
            if(!modificarRegistro(reg,i))
            {
                return false;
            }
        }
    }
    return true;
}
