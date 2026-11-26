#include <iostream>
#include <new>
#include "EntregaManager.h"
#include "Utilidades.h"

using namespace std;

void EntregaManager::mostrar(const Entrega &r) {
 cout<<"[Entrega] ";
 cout<<"idEntrega="<<r.getIdEntrega()<<" ";
 cout<<"idPaquete="<<r.getIdPaquete()<<" ";
 cout<<"idChofer="<<r.getIdChofer()<<" ";
 cout<<"idVehiculo="<<r.getIdVehiculo()<<" ";
 cout<<"fecha=";mostrarFecha(r.getFecha());cout<<" ";
 cout<<"estado="<<r.getEstado()<<" ";
 cout<<"motivo="<<r.getMotivo()<<"\n";
}
void EntregaManager::cargar() {
 cout<<"Las entregas se registran exclusivamente desde el menu Operaciones logisticas.\n";
}
void EntregaManager::listar() {
 int n=_archivo.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Entrega *v=new(std::nothrow) Entrega[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Entrega r;
  if(_archivo.leer(i,r))v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++)
   if(v[j].getFecha().comparar(v[pos].getFecha())<0)
    pos=j;
  if(pos!=i){
   Entrega aux=v[i];v[i]=v[pos];v[pos]=aux;
  }
 }
 cout<<"\n--- ENTREGAS POR FECHA ---\n";
 for(int i=0;i<cant;i++)mostrar(v[i]);
 delete[] v;
}
void EntregaManager::consultar() {
 int id=pedirEntero("ID a consultar: ");
 Entrega r;
 int pos=_archivo.buscarPorId(id);
 if(pos>=0&&_archivo.leer(pos,r))mostrar(r);
 else cout<<"No encontrado.\n";
}
bool EntregaManager::existe(int id) {
 return _archivo.buscarPorId(id)>=0;
}
void EntregaManager::registrar() {
 int id=pedirEntero("ID entrega: ");
 if(id<=0||existe(id)){
  cout<<"ID duplicado o invalido.\n";return;
 }
 int idPq=pedirEntero("ID paquete: ");
 Paquete pq;
 int pos=_archivoPaquete.buscarPorId(idPq);
 if(pos<0||!_archivoPaquete.leer(pos,pq)||
    pq.getEliminado()||pq.getEstado()==Paquete::ENTREGADO){
  cout<<"Paquete no disponible.\n";return;
 }
 Pedido pedido;
 int po=_archivoPedido.buscarPorId(pq.getIdPedido());
 if(po<0||!_archivoPedido.leer(po,pedido)||
    pedido.getEstado()<Pedido::PREPARADO){
  cout<<"Pedido no preparado.\n";return;
 }
 int chofer=pedirEntero("ID chofer: ");
 int vehiculo=pedirEntero("ID vehiculo: ");
 Chofer ch;
 Vehiculo ve;
 int pc=_archivoChofer.buscarPorId(chofer);
 int pv=_archivoVehiculo.buscarPorId(vehiculo);
 if(pc<0||!_archivoChofer.leer(pc,ch)||ch.getEliminado()||
    pv<0||!_archivoVehiculo.leer(pv,ve)||
    ve.getEliminado()||!ve.getDisponible()){
  cout<<"Chofer/vehiculo no disponible.\n";return;
 }
 if(pq.getPeso()<=0||ve.getCapacidadCarga()<pq.getPeso()){
  cout<<"El peso del paquete supera la capacidad del vehiculo, o no se establecio un peso valido.\n";
  return;
 }
 int resultado=pedirEntero("Resultado (1=exitosa, 0=no realizada): ");
 if(resultado!=0&&resultado!=1)return;
 Entrega e;
 e.setIdEntrega(id);
 e.setIdPaquete(idPq);
 e.asignar(chofer,vehiculo);
 e.setFecha(pedirFecha("Fecha de intento de entrega"));
 if(resultado==1)e.registrarExitosa();
 else{
  char motivo[100];
  pedirTexto("Motivo: ",motivo,100);
  e.registrarFallida(motivo);
 }
 if(!_archivo.guardar(e)){
  cout<<"Error al guardar entrega.\n";return;
 }
 if(e.fueExitosa())pq.marcarEntregado();
 else pq.despachar();
 _archivoPaquete.modificar(pos,pq);
 if(e.fueExitosa()){
  bool todos=true;
  for(int i=0;i<_archivoPaquete.cantidad();i++){
   Paquete p;
   if(_archivoPaquete.leer(i,p)&&
      p.getIdPedido()==pq.getIdPedido()&&!p.getEliminado()&&
      p.getEstado()!=Paquete::ENTREGADO)
    todos=false;
  }
  pedido.cambiarEstado(todos?Pedido::ENTREGADO:Pedido::DESPACHADO);
 }
 else pedido.cambiarEstado(Pedido::DESPACHADO);
 _archivoPedido.modificar(po,pedido);
 cout<<"Intento registrado.\n";
}
