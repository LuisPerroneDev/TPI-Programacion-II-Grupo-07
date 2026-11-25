
#include "Fecha.h"

Fecha::Fecha():_dia(0),_mes(0),_anio(0) {}

Fecha::Fecha(int d,int m,int a):_dia(0),_mes(0),_anio(0){
    establecer(d,m,a);
}

void Fecha::establecer(int d,int m,int a){
    int dias[12]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(a>0 && (a%400==0 || (a%4==0 && a%100!=0)))
        dias[1]=29;
    if(a>0 && m>=1 && m<=12 && d>=1 && d<=dias[m-1]){
        _dia=d;
        _mes=m;
        _anio=a;
    }
    else{
        _dia=0;
        _mes=0;
        _anio=0;
    }
}

int Fecha::getDia() const{return _dia;}
int Fecha::getMes() const{return _mes;}
int Fecha::getAnio() const{return _anio;}
bool Fecha::esValida() const{return _anio>0;}

int Fecha::comparar(const Fecha &o) const {
    if(_anio!=o._anio) return _anio<o._anio?-1:1;
    if(_mes!=o._mes) return _mes<o._mes?-1:1;
    if(_dia!=o._dia) return _dia<o._dia?-1:1;
    return 0;
}

