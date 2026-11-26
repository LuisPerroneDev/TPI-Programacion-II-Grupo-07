#include <iostream>
#include <new>
#include "PaqueteManager.h"
#include "Utilidades.h"

using namespace std;

void PaqueteManager::mostrar(const Paquete &r) {
 cout<<"[Paquete] ";
 cout<<"idPaquete="<<r.getIdPaquete()<<" ";
 cout<<"idPedido="<<r.getIdPedido()<<" ";
 cout<<"numeroBulto="<<r.getNumeroBulto()<<" ";
 cout<<"peso="<<r.getPeso()<<" ";
 cout<<"estado="<<r.getEstado()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void PaqueteManager::cargarCampos(Paquete &r, bool modificar) {
 r.setIdPedido(pedirEntero("idPedido: "));
 r.setNumeroBulto(pedirEntero("numeroBulto: "));
 if(!modificar)r.setEstado(Paquete::PREPARADO);
 r.cerrar(pedirReal("peso: "));
}
void PaqueteManager::cargar() {
 Paquete r;
 int id=pedirEntero("idPaquete: ");
 if(id<=0||existe(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdPaquete(id);
 cargarCampos(r,false);
 if(r.getPeso()<=0){
  cout<<"Peso invalido.\n";return;
 }
 if(_archivoPedido.buscarPorId(r.getIdPedido())<0){
  cout<<"Pedido inexistente.\n";return;
 }
 cout<<(_archivo.guardar(r)?"Registro guardado.\n":"Error al guardar.\n");
}
void PaqueteManager::listar() {
 int n=_archivo.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Paquete *v=new(std::nothrow) Paquete[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Paquete r;
  if(_archivo.leer(i,r)&&!r.getEliminado())
   v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++)
   if(v[j].getIdPedido()<v[pos].getIdPedido())pos=j;
  if(pos!=i){
   Paquete aux=v[i];v[i]=v[pos];v[pos]=aux;
  }
 }
 cout<<"\n--- PAQUETES POR PEDIDO ---\n";
 for(int i=0;i<cant;i++)mostrar(v[i]);
 delete[] v;
}
void PaqueteManager::consultar() {
 int id=pedirEntero("ID a consultar: ");
 Paquete r;
 int pos=_archivo.buscarPorId(id);
 if(pos>=0&&_archivo.leer(pos,r))mostrar(r);
 else cout<<"No encontrado.\n";
}
void PaqueteManager::baja() {
 int id=pedirEntero("ID a eliminar: ");
 Paquete r;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 r.setEliminado(true);
 cout<<(_archivo.modificar(pos,r)?"Baja logica realizada.\n":"Error.\n");
}
bool PaqueteManager::existe(int id) {
 return _archivo.buscarPorId(id)>=0;
}
void PaqueteManager::mostrarDetalle(const DetallePaquete &r) {
 cout<<"[DetallePaquete] ";
 cout<<"idPaquete="<<r.getIdPaquete()<<" ";
 cout<<"idProducto="<<r.getIdProducto()<<" ";
 cout<<"cantidad="<<r.getCantidad()<<"\n";
}
void PaqueteManager::cargarDetalle() {
 int id=pedirEntero("ID paquete: ");
 Paquete pq;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,pq)||
    pq.getEliminado()||pq.getEstado()!=Paquete::PREPARADO){
  cout<<"Paquete no editable.\n";return;
 }
 Pedido pedido;
 int pedidoPos=_archivoPedido.buscarPorId(pq.getIdPedido());
 if(pedidoPos<0||!_archivoPedido.leer(pedidoPos,pedido)||
    pedido.getEstado()!=Pedido::PICKING_COMPLETADO){
  cout<<"El pedido no tiene picking confirmado.\n";return;
 }
 int idProducto=pedirEntero("ID producto: ");
 int solicitado=0,empaquetado=0;
 for(int i=0;i<_archivoDetallePicking.cantidad();i++){
  DetallePicking d;
  Picking pi;
  if(!_archivoDetallePicking.leer(i,d)||d.getIdProducto()!=idProducto)continue;
  int p=_archivoPicking.buscarPorId(d.getIdPicking());
  if(p>=0&&_archivoPicking.leer(p,pi)&&
     pi.getIdPedido()==pq.getIdPedido()&&pi.getEstado()==Picking::CONFIRMADO)
   solicitado+=d.getCantidad();
 }
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  DetallePaquete d;
  Paquete otro;
  if(!_archivoDetalle.leer(i,d)||d.getIdProducto()!=idProducto)continue;
  int op=_archivo.buscarPorId(d.getIdPaquete());
  if(op>=0&&_archivo.leer(op,otro)&&
     otro.getIdPedido()==pq.getIdPedido()&&!otro.getEliminado())
   empaquetado+=d.getCantidad();
 }
 if(solicitado==0){
  cout<<"El producto no pertenece al picking confirmado.\n";return;
 }
 int cantidad=pedirEntero("Cantidad a embalar: ");
 if(cantidad<=0||cantidad>solicitado-empaquetado){
  cout<<"Excede lo pickeado pendiente.\n";return;
 }
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  DetallePaquete d;
  if(_archivoDetalle.leer(i,d)&&
     d.getIdPaquete()==id&&d.getIdProducto()==idProducto){
   d.setCantidad(d.getCantidad()+cantidad);
   cout<<(_archivoDetalle.modificar(i,d)?
    "Detalle actualizado.\n":"Error.\n");
   return;
  }
 }
 DetallePaquete d;
 d.setIdPaquete(id);
 d.setIdProducto(idProducto);
 d.setCantidad(cantidad);
 cout<<(_archivoDetalle.guardar(d)?
  "Detalle agregado.\n":"Error.\n");
}
void PaqueteManager::listarDetalle() {
 DetallePaquete reg;
 for(int i=0;i<_archivoDetalle.cantidad();i++)
  if(_archivoDetalle.leer(i,reg))mostrarDetalle(reg);
}
void PaqueteManager::consultarDetalle() {
 int id=pedirEntero("Numero de paquete: ");
 DetallePaquete r;
 bool encontrado=false;
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  if(_archivoDetalle.leer(i,r)&&r.getIdPaquete()==id){
   mostrarDetalle(r);encontrado=true;
  }
 }
 if(!encontrado)cout<<"No encontrado.\n";
}
void PaqueteManager::confirmarPacking() {
 int id=pedirEntero("Numero de pedido: ");
 Pedido pedido;
 int pos=_archivoPedido.buscarPorId(id);
 if(pos<0||!_archivoPedido.leer(pos,pedido)||
    pedido.getEstado()!=Pedido::PICKING_COMPLETADO||pedido.getEliminado()){
  cout<<"Pedido no listo para packing.\n";return;
 }
 int bultos=0;
 for(int i=0;i<_archivo.cantidad();i++){
  Paquete pq;
  if(_archivo.leer(i,pq)&&pq.getIdPedido()==id&&!pq.getEliminado())
   bultos++;
 }
 if(bultos==0){
  cout<<"No hay paquetes asociados.\n";return;
 }
 for(int i=0;i<_archivoDetallePedido.cantidad();i++){
  DetallePedido d;
  if(!_archivoDetallePedido.leer(i,d)||d.getIdPedido()!=id)
   continue;
  int total=0;
  for(int j=0;j<_archivoDetalle.cantidad();j++){
   DetallePaquete dp;
   Paquete pq;
   if(!_archivoDetalle.leer(j,dp)||dp.getIdProducto()!=d.getIdProducto())continue;
   int pp=_archivo.buscarPorId(dp.getIdPaquete());
   if(pp>=0&&_archivo.leer(pp,pq)&&
      pq.getIdPedido()==id&&!pq.getEliminado())
    total+=dp.getCantidad();
  }
  if(total!=d.getCantidad()){
   cout<<"Incompleto para producto "<<d.getIdProducto()
       <<": pedido "<<d.getCantidad()<<", embalado "<<total<<".\n";
   return;
  }
 }
 pedido.cambiarEstado(Pedido::PREPARADO);
 cout<<(_archivoPedido.modificar(pos,pedido)?
  "Packing completado; pedido preparado.\n":"Error.\n");
}
