#include <iostream>
#include <cstring>
#include <new>
#include "ClienteManager.h"
#include "Utilidades.h"

using namespace std;

void ClienteManager::mostrar(const Cliente &r) {

 cout<<"[Cliente] ";
 cout<<"idCliente="<<r.getIdCliente()<<" ";
 cout<<"razonSocial="<<r.getRazonSocial()<<" ";
 cout<<"cuit="<<r.getCuit()<<" ";
 cout<<"telefono="<<r.getTelefono()<<" ";
 cout<<"email="<<r.getEmail()<<" ";
 cout<<"domicilio="<<r.getDomicilio()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<" ";
 cout<<"\n";
}
void ClienteManager::cargarCampos(Cliente &r, bool modificar) {
    (void)modificar;
     {char v[50];pedirTexto("razonSocial: ",v,50);r.setRazonSocial(v);}
     {char v[14];pedirTexto("cuit: ",v,14);r.setCuit(v);}
     {char v[20];pedirTexto("telefono: ",v,20);r.setTelefono(v);}
     {char v[50];pedirTexto("email: ",v,50);r.setEmail(v);}
     {char v[100];pedirTexto("domicilio: ",v,100);r.setDomicilio(v);}
}
void ClienteManager::cargar() {
 Cliente r;
 int id=pedirEntero("idCliente: ");
 if(id<=0||existe(id)){
  cout<<"ID invalido o duplicado.\n";
  return;
 }
 r.setIdCliente(id);
 cargarCampos(r,false);
 cout<<(_archivo.guardar(r)?"Registro guardado.\n":"Error al guardar.\n");
}
void ClienteManager::listar() {
 int n=_archivo.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Cliente *v=new(std::nothrow) Cliente[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Cliente r;
  if(_archivo.leer(i,r)&&!r.getEliminado())
   v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++){
   if(strcmp(v[j].getRazonSocial(),v[pos].getRazonSocial())<0)
    pos=j;
  }
  if(pos!=i){
   Cliente aux=v[i];
   v[i]=v[pos];
   v[pos]=aux;
  }
 }
 cout<<"\n--- CLIENTES ORDENADOS POR RAZON SOCIAL ---\n";
 if(cant==0)cout<<"No hay registros activos.\n";
 for(int i=0;i<cant;i++)mostrar(v[i]);
 delete[] v;
}
void ClienteManager::consultar() {
 int id=pedirEntero("ID a consultar: ");
 Cliente r;
 int pos=_archivo.buscarPorId(id);
 if(pos>=0&&_archivo.leer(pos,r))mostrar(r);
 else cout<<"No encontrado.\n";
}
void ClienteManager::baja() {
 int id=pedirEntero("ID a eliminar: ");
 Cliente r;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,r)||r.getEliminado()){
  cout<<"No encontrado.\n";
  return;
 }
 r.darDeBaja();
 cout<<(_archivo.modificar(pos,r)?"Baja logica realizada.\n":"Error.\n");
}
bool ClienteManager::existe(int id) {
 return _archivo.buscarPorId(id)>=0;
}
