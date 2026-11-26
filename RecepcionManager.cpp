#include <iostream>
#include <new>
#include "RecepcionManager.h"
#include "Utilidades.h"

using namespace std;

void RecepcionManager::mostrar(const Recepcion &r) {
 cout<<"[Recepcion] ";
 cout<<"idRecepcion="<<r.getIdRecepcion()<<" ";
 cout<<"idCliente="<<r.getIdCliente()<<" ";
 cout<<"idSucursal="<<r.getIdSucursal()<<" ";
 cout<<"fecha=";mostrarFecha(r.getFecha());cout<<" ";
 cout<<"estado="<<r.getEstado()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void RecepcionManager::cargarCampos(Recepcion &r, bool modificar) {
 r.setIdCliente(pedirEntero("idCliente: "));
 r.setIdSucursal(pedirEntero("idSucursal: "));
 r.setFecha(pedirFecha("fecha:"));
 if(!modificar)r.setEstado(Recepcion::PENDIENTE);
}
void RecepcionManager::cargar() {
 Recepcion r;
 int id=pedirEntero("idRecepcion: ");
 if(id<=0||existe(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdRecepcion(id);
 cargarCampos(r,false);
 if(_archivoCliente.buscarPorId(r.getIdCliente())<0||
    _archivoSucursal.buscarPorId(r.getIdSucursal())<0){
  cout<<"Cliente o sucursal inexistente.\n";return;
 }
 cout<<(_archivo.guardar(r)?"Registro guardado.\n":"Error al guardar.\n");
}
void RecepcionManager::listar() {
 int n=_archivo.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Recepcion *v=new(std::nothrow) Recepcion[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Recepcion r;
  if(_archivo.leer(i,r)&&!r.getEliminado())
   v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++)
   if(v[j].getFecha().comparar(v[pos].getFecha())<0)
    pos=j;
  if(pos!=i){
   Recepcion aux=v[i];v[i]=v[pos];v[pos]=aux;
  }
 }
 cout<<"\n--- RECEPCIONES ---\n";
 for(int i=0;i<cant;i++)mostrar(v[i]);
 delete[] v;
}
void RecepcionManager::consultar() {
 int id=pedirEntero("ID a consultar: ");
 Recepcion r;
 int pos=_archivo.buscarPorId(id);
 if(pos>=0&&_archivo.leer(pos,r))mostrar(r);
 else cout<<"No encontrado.\n";
}
void RecepcionManager::baja() {
 int id=pedirEntero("ID a eliminar: ");
 Recepcion r;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 if(!r.anular()){
  cout<<"La recepcion ya esta confirmada, no se puede eliminar.\n";return;
 }
 cout<<(_archivo.modificar(pos,r)?"Baja logica realizada.\n":"Error.\n");
}
bool RecepcionManager::existe(int id) {
 return _archivo.buscarPorId(id)>=0;
}
void RecepcionManager::mostrarDetalle(const DetalleRecepcion &r) {
 cout<<"[DetalleRecepcion] ";
 cout<<"idRecepcion="<<r.getIdRecepcion()<<" ";
 cout<<"idProducto="<<r.getIdProducto()<<" ";
 cout<<"cantidad="<<r.getCantidad()<<"\n";
}
void RecepcionManager::cargarDetalle() {
 int id=pedirEntero("Numero de recepcion: ");
 Recepcion cab;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,cab)||cab.getEliminado()||
    cab.getEstado()!=Recepcion::PENDIENTE){
  cout<<"Recepcion inexistente o ya confirmada.\n";return;
 }
 int producto=pedirEntero("ID producto: ");
 Producto pr;
 int pp=_archivoProducto.buscarPorId(producto);
 if(pp<0||!_archivoProducto.leer(pp,pr)||pr.getEliminado()||
    pr.getIdCliente()!=cab.getIdCliente()||
    pr.getIdSucursal()!=cab.getIdSucursal()){
  cout<<"Producto incompatible con cliente/sucursal.\n";return;
 }
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  DetalleRecepcion d;
  if(_archivoDetalle.leer(i,d)&&
     d.getIdRecepcion()==id&&d.getIdProducto()==producto){
   cout<<"Producto ya agregado a esa recepcion.\n";return;
  }
 }
 int cant=pedirEntero("Cantidad positiva: ");
 if(cant<=0)return;
 DetalleRecepcion reg;
 reg.setIdRecepcion(id);
 reg.setIdProducto(producto);
 reg.setCantidad(cant);
 cout<<(_archivoDetalle.guardar(reg)?"Detalle guardado.\n":"Error de escritura.\n");
}
void RecepcionManager::listarDetalle() {
 DetalleRecepcion reg;
 for(int i=0;i<_archivoDetalle.cantidad();i++)
  if(_archivoDetalle.leer(i,reg))mostrarDetalle(reg);
}
void RecepcionManager::consultarDetalle() {
 int id=pedirEntero("Numero de recepcion: ");
 DetalleRecepcion r;
 bool encontrado=false;
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  if(_archivoDetalle.leer(i,r)&&r.getIdRecepcion()==id){
   mostrarDetalle(r);encontrado=true;
  }
 }
 if(!encontrado)cout<<"No encontrado.\n";
}
void RecepcionManager::confirmar() {
 int id=pedirEntero("Recepcion a confirmar: ");
 Recepcion cab;
 int pos=_archivo.buscarPorId(id);
 if(pos<0||!_archivo.leer(pos,cab)||cab.getEliminado()||
    cab.getEstado()!=Recepcion::PENDIENTE){
  cout<<"Recepcion inexistente o confirmada.\n";return;
 }
 int detalles=0;
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  DetalleRecepcion d;
  if(!_archivoDetalle.leer(i,d)||d.getIdRecepcion()!=id)continue;
  Producto pr;
  int pp=_archivoProducto.buscarPorId(d.getIdProducto());
  if(pp<0||!_archivoProducto.leer(pp,pr)||pr.getEliminado()){
   cout<<"Producto no disponible. Operacion detenida.\n";return;
  }
  detalles++;
 }
 if(detalles==0){
  cout<<"No hay detalles.\n";return;
 }
 for(int i=0;i<_archivoDetalle.cantidad();i++){
  DetalleRecepcion d;
  if(!_archivoDetalle.leer(i,d)||d.getIdRecepcion()!=id)continue;
  Producto pr;
  int pp=_archivoProducto.buscarPorId(d.getIdProducto());
  if(pp>=0&&_archivoProducto.leer(pp,pr)){
   pr.ingresarStock(d.getCantidad());
   if(!_archivoProducto.modificar(pp,pr)){
    cout<<"ERROR: fallo de stock, revisar antes de reintentar.\n";
    return;
   }
  }
 }
 cab.confirmar();
 cout<<(_archivo.modificar(pos,cab)?
  "Recepcion confirmada, stock actualizado.\n":
  "ERROR: fallo al confirmar cabecera. Revisar stock.\n");
}
