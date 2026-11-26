#include <iostream>
#include <cstring>
#include <new>
#include "VehiculoManager.h"
#include "Utilidades.h"

using namespace std;

void VehiculoManager::mostrar(const Vehiculo &r) {
 cout<<"[Vehiculo] ";
 cout<<"idVehiculo="<<r.getIdVehiculo()<<" ";
 cout<<"patente="<<r.getPatente()<<" ";
 cout<<"marca="<<r.getMarca()<<" ";
 cout<<"modelo="<<r.getModelo()<<" ";
 cout<<"capacidadCarga="<<r.getCapacidadCarga()<<" ";
 cout<<"disponible="<<r.getDisponible()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void VehiculoManager::cargarCampos(Vehiculo &r, bool modificar) {
 (void)modificar;
 {char v[10];pedirTexto("patente: ",v,10);r.setPatente(v);}
 {char v[30];pedirTexto("marca: ",v,30);r.setMarca(v);}
 {char v[30];pedirTexto("modelo: ",v,30);r.setModelo(v);}
 r.setCapacidadCarga(pedirReal("capacidadCarga: "));
 r.setDisponible(pedirEntero("disponible (1/0): ")!=0);
}
void VehiculoManager::cargar() {
 Vehiculo r;
 int id=pedirEntero("idVehiculo: ");
 if(id<=0||existe(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdVehiculo(id);
 cargarCampos(r,false);
 cout<<(_archivo.guardar(r)?"Registro guardado.\n":"Error al guardar.\n");
}
void VehiculoManager::listar() {
 int n=_archivo.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Vehiculo *v=new(std::nothrow) Vehiculo[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Vehiculo r;
  if(_archivo.leer(i,r)&&!r.getEliminado())
   v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++)
   if(strcmp(v[j].getPatente(),v[pos].getPatente())<0)
    pos=j;
  if(pos!=i){
   Vehiculo aux=v[i];v[i]=v[pos];v[pos]=aux;
  }
 }
 cout<<"\n--- VEHICULOS POR PATENTE ---\n";
 for(int i=0;i<cant;i++)mostrar(v[i]);
 delete[] v;
}
void VehiculoManager::consultar() {
 int id=pedirEntero("ID a consultar: ");
 Vehiculo r;
 int pos=_archivo.buscarPorId(id);
 if(pos>=0&&_archivo.leer(pos,r))mostrar(r);
 else cout<<"No encontrado.\n";
}
void VehiculoManager::baja() {
 int id=pedirEntero("ID a eliminar: ");
 Vehiculo r;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 r.darDeBaja();
 cout<<(_archivo.modificar(pos,r)?"Baja logica realizada.\n":"Error.\n");
}
bool VehiculoManager::existe(int id) {
 return _archivo.buscarPorId(id)>=0;
}
