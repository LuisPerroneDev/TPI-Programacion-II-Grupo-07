#include <iostream>
#include <new>
#include "SucursalManager.h"
#include "Utilidades.h"

using namespace std;

void SucursalManager::mostrar(const Sucursal &r) {
 cout<<"[Sucursal] ";
 cout<<"idSucursal="<<r.getIdSucursal()<<" ";
 cout<<"nombre="<<r.getNombre()<<" ";
 cout<<"direccion="<<r.getDireccion()<<" ";
 cout<<"localidad="<<r.getLocalidad()<<" ";
 cout<<"provincia="<<r.getProvincia()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void SucursalManager::cargarCampos(Sucursal &r, bool modificar) {
 (void)modificar;
 {char v[50];pedirTexto("nombre: ",v,50);r.setNombre(v);}
 {char v[100];pedirTexto("direccion: ",v,100);r.setDireccion(v);}
 {char v[50];pedirTexto("localidad: ",v,50);r.setLocalidad(v);}
 {char v[50];pedirTexto("provincia: ",v,50);r.setProvincia(v);}
}
void SucursalManager::cargar() {
 Sucursal r;
 int id=pedirEntero("idSucursal: ");
 if(id<=0||existe(id)){
  cout<<"ID invalido o duplicado.\n";
  return;
 }
 r.setIdSucursal(id);
 cargarCampos(r,false);
 cout<<(_archivo.guardar(r)?"Registro guardado.\n":"Error al guardar.\n");
}
void SucursalManager::listar() {
 int n=_archivo.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Sucursal *v=new(std::nothrow) Sucursal[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Sucursal r;
  if(_archivo.leer(i,r)&&!r.getEliminado())
   v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++)
   if(v[j].getIdSucursal()<v[pos].getIdSucursal())pos=j;
  if(pos!=i){
   Sucursal aux=v[i];v[i]=v[pos];v[pos]=aux;
  }
 }
 cout<<"\n--- SUCURSALES ---\n";
 for(int i=0;i<cant;i++)mostrar(v[i]);
 delete[] v;
}
void SucursalManager::consultar() {
 int id=pedirEntero("ID a consultar: ");
 Sucursal r;
 int pos=_archivo.buscarPorId(id);
 if(pos>=0&&_archivo.leer(pos,r))mostrar(r);
 else cout<<"No encontrado.\n";
}
void SucursalManager::baja() {
 int id=pedirEntero("ID a eliminar: ");
 Sucursal r;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 r.darDeBaja();
 cout<<(_archivo.modificar(pos,r)?"Baja logica realizada.\n":"Error.\n");
}
bool SucursalManager::existe(int id) {
 return _archivo.buscarPorId(id)>=0;
}
