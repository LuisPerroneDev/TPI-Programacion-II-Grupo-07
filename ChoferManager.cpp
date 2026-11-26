#include <iostream>
#include <cstring>
#include <new>
#include "ChoferManager.h"
#include "Utilidades.h"

using namespace std;

void ChoferManager::mostrar(const Chofer &r) {
 cout<<"[Chofer] ";
 cout<<"idChofer="<<r.getIdChofer()<<" ";
 cout<<"dni="<<r.getDni()<<" ";
 cout<<"nombre="<<r.getNombre()<<" ";
 cout<<"apellido="<<r.getApellido()<<" ";
 cout<<"telefono="<<r.getTelefono()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void ChoferManager::cargarCampos(Chofer &r, bool modificar) {
 (void)modificar;
 r.setDni(pedirEntero("dni: "));
 {char v[30];pedirTexto("nombre: ",v,30);r.setNombre(v);}
 {char v[30];pedirTexto("apellido: ",v,30);r.setApellido(v);}
 {char v[20];pedirTexto("telefono: ",v,20);r.setTelefono(v);}
}
void ChoferManager::cargar() {
 Chofer r;
 int id=pedirEntero("idChofer: ");
 if(id<=0||existe(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdChofer(id);
 cargarCampos(r,false);
 cout<<(_archivo.guardar(r)?"Registro guardado.\n":"Error al guardar.\n");
}
void ChoferManager::listar() {
 int n=_archivo.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Chofer *v=new(std::nothrow) Chofer[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Chofer r;
  if(_archivo.leer(i,r)&&!r.getEliminado())
   v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++)
   if(strcmp(v[j].getApellido(),v[pos].getApellido())<0)
    pos=j;
  if(pos!=i){
   Chofer aux=v[i];v[i]=v[pos];v[pos]=aux;
  }
 }
 cout<<"\n--- CHOFERES POR APELLIDO ---\n";
 for(int i=0;i<cant;i++)mostrar(v[i]);
 delete[] v;
}
void ChoferManager::consultar() {
 int id=pedirEntero("ID a consultar: ");
 Chofer r;
 int pos=_archivo.buscarPorId(id);
 if(pos>=0&&_archivo.leer(pos,r))mostrar(r);
 else cout<<"No encontrado.\n";
}
void ChoferManager::baja() {
 int id=pedirEntero("ID a eliminar: ");
 Chofer r;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 r.darDeBaja();
 cout<<(_archivo.modificar(pos,r)?"Baja logica realizada.\n":"Error.\n");
}
bool ChoferManager::existe(int id) {
 return _archivo.buscarPorId(id)>=0;
}
