#include <iostream>
#include <new>
#include "PedidoManager.h"
#include "Utilidades.h"

using namespace std;

void PedidoManager::mostrar(const Pedido &r) {
 cout<<"[Pedido] ";
 cout<<"idPedido="<<r.getIdPedido()<<" ";
 cout<<"idCliente="<<r.getIdCliente()<<" ";
 cout<<"idSucursal="<<r.getIdSucursal()<<" ";
 cout<<"fecha=";mostrarFecha(r.getFecha());cout<<" ";
 cout<<"nombreDestinatario="<<r.getNombreDestinatario()<<" ";
 cout<<"direccionDestinatario="<<r.getDireccionDestinatario()<<" ";
 cout<<"telefonoDestinatario="<<r.getTelefonoDestinatario()<<" ";
 cout<<"estado="<<r.getEstado()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void PedidoManager::cargarCampos(Pedido &r, bool modificar) {
 r.setIdCliente(pedirEntero("idCliente: "));
 r.setIdSucursal(pedirEntero("idSucursal: "));
 r.setFecha(pedirFecha("fecha:"));
 {char v[50];pedirTexto("nombreDestinatario: ",v,50);r.setNombreDestinatario(v);}
 {char v[100];pedirTexto("direccionDestinatario: ",v,100);r.setDireccionDestinatario(v);}
 {char v[20];pedirTexto("telefonoDestinatario: ",v,20);r.setTelefonoDestinatario(v);}
 if(!modificar)r.setEstado(Pedido::RECIBIDO);
}
void PedidoManager::cargar() {
 Pedido r;
 int id=pedirEntero("idPedido: ");
 if(id<=0||existe(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdPedido(id);
 cargarCampos(r,false);
 if(_archivoCliente.buscarPorId(r.getIdCliente())<0||
    _archivoSucursal.buscarPorId(r.getIdSucursal())<0){
  cout<<"Cliente o sucursal inexistente.\n";return;
 }
 cout<<(_archivo.guardar(r)?"Registro guardado.\n":"Error al guardar.\n");
}
void PedidoManager::listar() {
 int n=_archivo.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 int tipo=pedirEntero("Orden 1-Fecha / 2-Estado: ");
 if(tipo!=2)tipo=1;
 Pedido *v=new(std::nothrow) Pedido[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Pedido r;
  if(_archivo.leer(i,r)&&!r.getEliminado())
   v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++){
   if((tipo==2 ?
      v[j].getEstado()<v[pos].getEstado() :
      v[j].getFecha().comparar(v[pos].getFecha())<0))
    pos=j;
  }
  if(pos!=i){
   Pedido aux=v[i];v[i]=v[pos];v[pos]=aux;
  }
 }
 cout<<"\n--- PEDIDOS ---\n";
 for(int i=0;i<cant;i++)mostrar(v[i]);
 delete[] v;
}
void PedidoManager::consultar() {
 int id=pedirEntero("ID a consultar: ");
 Pedido r;
 int pos=_archivo.buscarPorId(id);
 if(pos>=0&&_archivo.leer(pos,r))mostrar(r);
 else cout<<"No encontrado.\n";
}
void PedidoManager::baja() {
 int id=pedirEntero("ID a eliminar: ");
 Pedido r;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 if(!r.cancelar()){
  cout<<"El pedido ya esta en proceso, no se puede eliminar.\n";return;
 }
 cout<<(_archivo.modificar(pos,r)?"Baja logica realizada.\n":"Error.\n");
}
bool PedidoManager::existe(int id) {
 return _archivo.buscarPorId(id)>=0;
}
void PedidoManager::mostrarDetalle(const DetallePedido &r) {
 cout<<"[DetallePedido] ";
 cout<<"idPedido="<<r.getIdPedido()<<" ";
 cout<<"idProducto="<<r.getIdProducto()<<" ";
 cout<<"cantidad="<<r.getCantidad()<<"\n";
}
void PedidoManager::cargarDetalle() {
 int id=pedirEntero("Numero de pedido: ");
 Pedido cab;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,cab)||cab.getEliminado()||
    cab.getEstado()!=Pedido::RECIBIDO){
  cout<<"Pedido inexistente o en proceso.\n";return;
 }
 int producto=pedirEntero("ID producto: ");
 Producto pr;
 int pp=_archivoProducto.buscarPorId(producto);
 if(pp<0||!_archivoProducto.leer(pp,pr)||pr.getEliminado()||
    pr.getIdCliente()!=cab.getIdCliente()||
    pr.getIdSucursal()!=cab.getIdSucursal()){
  cout<<"Producto incompatible.\n";return;
 }
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  DetallePedido d;
  if(_archivoDetalle.leer(i,d)&&
     d.getIdPedido()==id&&d.getIdProducto()==producto){
   cout<<"Producto duplicado.\n";return;
  }
 }
 int cant=pedirEntero("Cantidad solicitada: ");
 if(cant<=0)return;
 DetallePedido d;
 d.setIdPedido(id);
 d.setIdProducto(producto);
 d.setCantidad(cant);
 cout<<(_archivoDetalle.guardar(d)?"Detalle guardado.\n":"Error.\n");
}
void PedidoManager::listarDetalle() {
 DetallePedido reg;
 for(int i=0;i<_archivoDetalle.cantidad();i++)
  if(_archivoDetalle.leer(i,reg))mostrarDetalle(reg);
}
void PedidoManager::consultarDetalle() {
 int id=pedirEntero("Numero de pedido: ");
 DetallePedido r;
 bool encontrado=false;
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  if(_archivoDetalle.leer(i,r)&&r.getIdPedido()==id){
   mostrarDetalle(r);encontrado=true;
  }
 }
 if(!encontrado)cout<<"No encontrado.\n";
}
