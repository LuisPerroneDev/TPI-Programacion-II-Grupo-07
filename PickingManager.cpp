#include <iostream>
#include <new>
#include "PickingManager.h"
#include "Utilidades.h"

using namespace std;

void PickingManager::mostrar(const Picking &r) {
 cout<<"[Picking] ";
 cout<<"idPicking="<<r.getIdPicking()<<" ";
 cout<<"idPedido="<<r.getIdPedido()<<" ";
 cout<<"fechaInicio=";mostrarFecha(r.getFechaInicio());cout<<" ";
 cout<<"fechaFin=";mostrarFecha(r.getFechaFin());cout<<" ";
 cout<<"estado="<<r.getEstado()<<"\n";
}
void PickingManager::cargarCampos(Picking &r, bool modificar) {
 r.setIdPedido(pedirEntero("idPedido: "));
 if(!modificar)r.iniciar(pedirFecha("fechaInicio:"));
}
void PickingManager::cargar() {
 Picking r;
 int id=pedirEntero("idPicking: ");
 if(id<=0||existe(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdPicking(id);
 cargarCampos(r,false);
 if(_archivoPedido.buscarPorId(r.getIdPedido())<0){
  cout<<"Pedido inexistente.\n";return;
 }
 cout<<(_archivo.guardar(r)?"Registro guardado.\n":"Error al guardar.\n");
}
void PickingManager::listar() {
 int n=_archivo.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Picking *v=new(std::nothrow) Picking[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Picking r;
  if(_archivo.leer(i,r))v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++)
   if(v[j].getFechaInicio().comparar(v[pos].getFechaInicio())<0)
    pos=j;
  if(pos!=i){
   Picking aux=v[i];v[i]=v[pos];v[pos]=aux;
  }
 }
 cout<<"\n--- PICKING POR FECHA INICIO ---\n";
 for(int i=0;i<cant;i++)mostrar(v[i]);
 delete[] v;
}
void PickingManager::consultar() {
 int id=pedirEntero("ID a consultar: ");
 Picking r;
 int pos=_archivo.buscarPorId(id);
 if(pos>=0&&_archivo.leer(pos,r))mostrar(r);
 else cout<<"No encontrado.\n";
}
bool PickingManager::existe(int id) {
 return _archivo.buscarPorId(id)>=0;
}
void PickingManager::mostrarDetalle(const DetallePicking &r) {
 cout<<"[DetallePicking] ";
 cout<<"idPicking="<<r.getIdPicking()<<" ";
 cout<<"idProducto="<<r.getIdProducto()<<" ";
 cout<<"cantidad="<<r.getCantidad()<<"\n";
}
void PickingManager::listarDetalle() {
 DetallePicking reg;
 for(int i=0;i<_archivoDetalle.cantidad();i++)
  if(_archivoDetalle.leer(i,reg))mostrarDetalle(reg);
}
void PickingManager::consultarDetalle() {
 int id=pedirEntero("Numero de picking: ");
 DetallePicking r;
 bool encontrado=false;
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  if(_archivoDetalle.leer(i,r)&&r.getIdPicking()==id){
   mostrarDetalle(r);encontrado=true;
  }
 }
 if(!encontrado)cout<<"No encontrado.\n";
}
void PickingManager::comenzar() {
 int id=pedirEntero("Numero de picking: ");
 Picking pic;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,pic)||pic.getEstado()!=Picking::INICIADO){
  cout<<"Picking inexistente o confirmado.\n";return;
 }
 Pedido pedido;
 int pp=_archivoPedido.buscarPorId(pic.getIdPedido());
 if(pp<0||!_archivoPedido.leer(pp,pedido)||
    pedido.getEliminado()||pedido.getEstado()>Pedido::EN_PREPARACION){
  cout<<"Pedido no admite picking.\n";return;
 }
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  DetallePicking d;
  if(_archivoDetalle.leer(i,d)&&d.getIdPicking()==id){
   cout<<"El picking ya tiene detalles.\n";return;
  }
 }
 int cant=0;
 for(int i=0;i<_archivoDetallePedido.cantidad();i++){
  DetallePedido d;
  if(!_archivoDetallePedido.leer(i,d)||d.getIdPedido()!=pic.getIdPedido())
   continue;
  DetallePicking dp;
  dp.setIdPicking(id);
  dp.setIdProducto(d.getIdProducto());
  dp.setCantidad(d.getCantidad());
  if(!_archivoDetalle.guardar(dp)){
   cout<<"Error al guardar detalles.\n";return;
  }
  cant++;
 }
 if(cant==0){
  cout<<"Pedido sin detalle.\n";return;
 }
 pedido.cambiarEstado(Pedido::EN_PREPARACION);
 _archivoPedido.modificar(pp,pedido);
 cout<<"Picking preparado con "<<cant<<" lineas.\n";
}
void PickingManager::confirmar() {
 int id=pedirEntero("ID picking: ");
 Picking pic;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,pic)||pic.getEstado()!=Picking::INICIADO){
  cout<<"Picking no existe o ya confirmado.\n";return;
 }
 Pedido pedido;
 int pedidoPos=_archivoPedido.buscarPorId(pic.getIdPedido());
 if(pedidoPos<0||!_archivoPedido.leer(pedidoPos,pedido)||
    pedido.getEliminado()||pedido.getEstado()!=Pedido::EN_PREPARACION){
  cout<<"Estado del pedido incorrecto.\n";return;
 }
 int cant=0;
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  DetallePicking dp;
  if(!_archivoDetalle.leer(i,dp)||dp.getIdPicking()!=id)
   continue;
  Producto prod;
  int pp=_archivoProducto.buscarPorId(dp.getIdProducto());
  if(pp<0||!_archivoProducto.leer(pp,prod)||
     prod.getEliminado()||prod.getStockDisponible()<dp.getCantidad()){
   cout<<"Falta stock disponible para el producto "<<dp.getIdProducto()
       <<". No se confirma.\n";
   return;
  }
  cant++;
 }
 if(cant==0){
  cout<<"Picking sin detalle.\n";return;
 }
 Fecha fin=pedirFecha("Fecha de fin de picking");
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  DetallePicking dp;
  if(!_archivoDetalle.leer(i,dp)||dp.getIdPicking()!=id)
   continue;
  Producto prod;
  int pp=_archivoProducto.buscarPorId(dp.getIdProducto());
  if(pp>=0&&_archivoProducto.leer(pp,prod)){
   if(!prod.descontarStock(dp.getCantidad())||
      !_archivoProducto.modificar(pp,prod)){
    cout<<"ERROR al modificar stock. Revisar antes de reintentar.\n";
    return;
   }
  }
 }
 pic.confirmar(fin);
 if(!_archivo.modificar(pos,pic)){
  cout<<"ERROR al actualizar picking.\n";return;
 }
 pedido.cambiarEstado(Pedido::PICKING_COMPLETADO);
 _archivoPedido.modificar(pedidoPos,pedido);
 cout<<"Picking confirmado, stock descontado.\n";
}
