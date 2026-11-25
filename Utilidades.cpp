#include <iostream>
#include <limits>
#include "Utilidades.h"
using namespace std;

int pedirEntero(const char *texto){
 int n;
 while(true){
  cout<<texto;
  if(cin>>n)return n;
  if(cin.eof())return 0;
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(),'\n');
  cout<<"Valor invalido.\n";
 }
}
float pedirReal(const char *texto){
 float n;
 while(true){
  cout<<texto;
  if(cin>>n)return n;
  if(cin.eof())return 0.0f;
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(),'\n');
  cout<<"Valor invalido.\n";
 }
}
void pedirTexto(const char *titulo,char *destino,int capacidad){
 cout<<titulo;
 cin>>ws;
 cin.getline(destino,capacidad);
 if(cin.fail()){
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(),'\n');
 }
}
Fecha pedirFecha(const char *titulo){
 Fecha f;
 do{
  cout<<titulo<<"\n";
  int d=pedirEntero("Dia: ");
  int m=pedirEntero("Mes: ");
  int a=pedirEntero("Anio: ");
  f.establecer(d,m,a);
  if(!f.esValida())cout<<"Fecha invalida.\n";
 }while(!f.esValida());
 return f;
}
void mostrarFecha(const Fecha &f){
 cout<<f.getDia()<<'/'<<f.getMes()<<'/'<<f.getAnio();
}
