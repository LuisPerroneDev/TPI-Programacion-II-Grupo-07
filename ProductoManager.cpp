#include <iostream>
#include <cstring>
#include <new>
#include "ProductoManager.h"
#include "Utilidades.h"

using namespace std;

void ProductoManager::mostrar(const Producto &r) {
 cout<<"[Producto] ";
 cout<<"idProducto="<<r.getIdProducto()<<" ";
 cout<<"idCliente="<<r.getIdCliente()<<" ";
 cout<<"idSucursal="<<r.getIdSucursal()<<" ";
 cout<<"sku="<<r.getSku()<<" ";
 cout<<"descripcion="<<r.getDescripcion()<<" ";
 cout<<"stock="<<r.getStock()<<" ";
 cout<<"ubicacion="<<r.getUbicacion()<<" ";
 cout<<"stockBloqueado="<<r.getStockBloqueado()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void ProductoManager::cargarCampos(Producto &r, bool modificar) {
 r.setIdCliente(pedirEntero("idCliente: "));
 r.setIdSucursal(pedirEntero("idSucursal: "));
 {char v[20];pedirTexto("sku: ",v,20);r.setSku(v);}
 {char v[50];pedirTexto("descripcion: ",v,50);r.setDescripcion(v);}
 if(!modificar)r.setStock(0);
 {char v[20];pedirTexto("ubicacion: ",v,20);r.setUbicacion(v);}
 if(!modificar)r.setStockBloqueado(0);
}
void ProductoManager::cargar() {
 Producto r;
 int id=pedirEntero("idProducto: ");
 if(id<=0||existe(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdProducto(id);
 cargarCampos(r,false);
 if(_archivoCliente.buscarPorId(r.getIdCliente())<0||
    _archivoSucursal.buscarPorId(r.getIdSucursal())<0){
  cout<<"Cliente o sucursal inexistente.\n";return;
 }
 for(int i=0;i<_archivo.cantidad();i++){
  Producto otro;
  if(_archivo.leer(i,otro)&&
     otro.getIdCliente()==r.getIdCliente()&&
     otro.getIdSucursal()==r.getIdSucursal()&&
     strcmp(otro.getSku(),r.getSku())==0){
   cout<<"El SKU ya existe para ese cliente y sucursal.\n";
   return;
  }
 }
 cout<<(_archivo.guardar(r)?"Registro guardado.\n":"Error al guardar.\n");
}
void ProductoManager::listar() {
 int n=_archivo.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 int tipo=pedirEntero("Orden 1-SKU / 2-Descripcion / 3-Stock: ");
 if(tipo!=1&&tipo!=2&&tipo!=3)tipo=1;
 Producto *v=new(std::nothrow) Producto[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Producto r;
  if(_archivo.leer(i,r)&&!r.getEliminado())
   v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++){
   const Producto &a=v[j],&b=v[pos];
   bool menor=(tipo==2 ?
     strcmp(a.getDescripcion(),b.getDescripcion())<0 :
     tipo==3 ? a.getStock()>b.getStock() :
     strcmp(a.getSku(),b.getSku())<0);
   if(menor)pos=j;
  }
  if(pos!=i){
   Producto aux=v[i];v[i]=v[pos];v[pos]=aux;
  }
 }
 cout<<"\n--- PRODUCTOS ---\n";
 for(int i=0;i<cant;i++)mostrar(v[i]);
 delete[] v;
}
void ProductoManager::consultar() {
 int id=pedirEntero("ID a consultar: ");
 Producto r;
 int pos=_archivo.buscarPorId(id);
 if(pos>=0&&_archivo.leer(pos,r))mostrar(r);
 else cout<<"No encontrado.\n";
}
void ProductoManager::baja() {
 int id=pedirEntero("ID a eliminar: ");
 Producto r;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 r.setEliminado(true);
 cout<<(_archivo.modificar(pos,r)?"Baja logica realizada.\n":"Error.\n");
}
bool ProductoManager::existe(int id) {
 return _archivo.buscarPorId(id)>=0;
}
void ProductoManager::administrarStockBloqueado() {
 int id=pedirEntero("ID producto: ");
 Producto p;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,p)||p.getEliminado()){
  cout<<"Producto inexistente o eliminado.\n";return;
 }
 cout<<"Producto: "<<p.getSku()
     <<" | Total: "<<p.getStock()
     <<" | Bloqueado: "<<p.getStockBloqueado()
     <<" | Disponible: "<<p.getStockDisponible()<<"\n";
 int nuevo=pedirEntero("Nueva cantidad bloqueada (entre 0 y stock): ");
 int actual=p.getStockBloqueado();
 bool ok=nuevo>=actual?
  p.bloquearStock(nuevo-actual):
  p.desbloquearStock(actual-nuevo);
 if(nuevo<0||!ok){
  cout<<"No se puede bloquear mas stock del disponible fisicamente.\n";
  return;
 }
 cout<<(_archivo.modificar(pos,p)?
  "Stock bloqueado actualizado.\n":"Error al guardar stock.\n");
}
