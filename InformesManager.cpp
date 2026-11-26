#include <iostream>
#include <iomanip>
#include <cstring>
#include <new>
#include "InformesManager.h"
#include "Utilidades.h"

using namespace std;

void InformesManager::pedidosMes() {
 int anio=pedirEntero("Anio: ");
 int meses[12]={};
 Pedido p;
 for(int i=0;i<_archivoPedido.cantidad();i++){
  if(_archivoPedido.leer(i,p)&&!p.getEliminado()&&
     p.getFecha().getAnio()==anio)
   meses[p.getFecha().getMes()-1]++;
 }
 for(int i=0;i<12;i++)
  cout<<"Mes "<<i+1<<": "<<meses[i]<<" pedidos\n";
}
void InformesManager::pedidosCliente() {
 Fecha ini=pedirFecha("Desde"),fin=pedirFecha("Hasta");
 Cliente c;
 Pedido p;
 for(int i=0;i<_archivoCliente.cantidad();i++){
  if(!_archivoCliente.leer(i,c)||c.getEliminado())continue;
  int cantidad=0;
  for(int j=0;j<_archivoPedido.cantidad();j++){
   if(_archivoPedido.leer(j,p)&&!p.getEliminado()&&
      p.getIdCliente()==c.getIdCliente()&&
      p.getFecha().comparar(ini)>=0&&p.getFecha().comparar(fin)<=0)
    cantidad++;
  }
  cout<<c.getRazonSocial()<<": "<<cantidad<<"\n";
 }
}
void InformesManager::productosSalida() {
 Fecha desde=pedirFecha("Desde"),hasta=pedirFecha("Hasta");
 Producto prod;
 DetallePicking dp;
 Picking pi;
 int n=_archivoProducto.cantidad();
 int *totales=new(nothrow) int[n]();
 int *indices=new(nothrow) int[n];
 if(totales==nullptr||indices==nullptr){
  delete[] totales;
  delete[] indices;
  cout<<"No hay memoria disponible.\n";
  return;
 }
 for(int i=0;i<n;i++)indices[i]=i;
 for(int i=0;i<_archivoDetallePicking.cantidad();i++){
  if(!_archivoDetallePicking.leer(i,dp))continue;
  int pp=_archivoPicking.buscarPorId(dp.getIdPicking());
  if(pp<0||!_archivoPicking.leer(pp,pi)||
     pi.getEstado()!=Picking::CONFIRMADO||
     pi.getFechaFin().comparar(desde)<0||
     pi.getFechaFin().comparar(hasta)>0)continue;
  for(int j=0;j<n;j++){
   if(_archivoProducto.leer(j,prod)&&
      prod.getIdProducto()==dp.getIdProducto())
    totales[j]+=dp.getCantidad();
  }
 }
 for(int i=0;i<n-1;i++){
  int max=i;
  for(int j=i+1;j<n;j++)
   if(totales[indices[j]]>totales[indices[max]])max=j;
  int aux=indices[i];
  indices[i]=indices[max];
  indices[max]=aux;
 }
 cout<<"PRODUCTOS CON MAYOR SALIDA (de mayor a menor):\n";
 for(int i=0;i<n;i++){
  int pos=indices[i];
  if(_archivoProducto.leer(pos,prod)&&
     !prod.getEliminado()&&totales[pos]>0)
   cout<<prod.getSku()<<" | "<<prod.getDescripcion()
       <<" | "<<totales[pos]<<" unidades\n";
 }
 delete[] indices;
 delete[] totales;
}
void InformesManager::inventario() {
 Producto p;
 for(int i=0;i<_archivoProducto.cantidad();i++){
  if(_archivoProducto.leer(i,p)&&!p.getEliminado()){
   cout<<p.getSku()
       <<" total="<<p.getStock()
       <<" bloqueado="<<p.getStockBloqueado()
       <<" disponible="<<p.getStockDisponible()<<" ";
   int estado=p.getEstadoProducto();
   cout<<(estado==Producto::SIN_STOCK?"SIN STOCK":
          estado==Producto::BLOQUEADO?"BLOQUEADO":"DISPONIBLE")<<"\n";
  }
 }
}
void InformesManager::stockCliente() {
 Cliente c;
 Producto p;
 for(int i=0;i<_archivoCliente.cantidad();i++){
  if(_archivoCliente.leer(i,c)&&!c.getEliminado()){
   int total=0,bloqueado=0;
   for(int j=0;j<_archivoProducto.cantidad();j++){
    if(_archivoProducto.leer(j,p)&&!p.getEliminado()&&
       p.getIdCliente()==c.getIdCliente()){
     total+=p.getStock();
     bloqueado+=p.getStockBloqueado();
    }
   }
   cout<<c.getRazonSocial()<<" total="<<total
       <<" bloqueado="<<bloqueado
       <<" disponible="<<total-bloqueado<<"\n";
  }
 }
}
void InformesManager::choferes() {
 Fecha desde=pedirFecha("Desde"),hasta=pedirFecha("Hasta");
 Chofer c;
 Entrega e;
 for(int i=0;i<_archivoChofer.cantidad();i++){
  if(_archivoChofer.leer(i,c)&&!c.getEliminado()){
   int n=0;
   for(int j=0;j<_archivoEntrega.cantidad();j++){
    if(_archivoEntrega.leer(j,e)&&
       e.getIdChofer()==c.getIdChofer()&&e.fueExitosa()&&
       e.getFecha().comparar(desde)>=0&&
       e.getFecha().comparar(hasta)<=0)n++;
   }
   cout<<c.getApellido()<<", "<<c.getNombre()<<": "<<n<<"\n";
  }
 }
}
void InformesManager::efectividad() {
 Fecha desde=pedirFecha("Desde"),hasta=pedirFecha("Hasta");
 Entrega e;
 int total=0,exitos=0;
 for(int i=0;i<_archivoEntrega.cantidad();i++){
  if(_archivoEntrega.leer(i,e)&&
     e.getFecha().comparar(desde)>=0&&
     e.getFecha().comparar(hasta)<=0){
   total++;
   if(e.fueExitosa())exitos++;
  }
 }
 cout<<"Intentos: "<<total
     <<"; exitosas: "<<exitos
     <<"; no realizadas: "<<total-exitos
     <<"; exito: "<<fixed<<setprecision(2)
     <<(total==0?0.0:100.0*exitos/total)<<"%\n";
}
void InformesManager::recibida() {
 Fecha desde=pedirFecha("Desde"),hasta=pedirFecha("Hasta");
 Cliente c;
 Recepcion r;
 DetalleRecepcion d;
 int general=0;
 for(int i=0;i<_archivoCliente.cantidad();i++){
  if(_archivoCliente.leer(i,c)&&!c.getEliminado()){
   int cant=0;
   for(int j=0;j<_archivoRecepcion.cantidad();j++){
    if(_archivoRecepcion.leer(j,r)&&!r.getEliminado()&&
       r.getEstado()==Recepcion::CONFIRMADA&&
       r.getIdCliente()==c.getIdCliente()&&
       r.getFecha().comparar(desde)>=0&&
       r.getFecha().comparar(hasta)<=0){
     for(int k=0;k<_archivoDetalleRecepcion.cantidad();k++){
      if(_archivoDetalleRecepcion.leer(k,d)&&
         d.getIdRecepcion()==r.getIdRecepcion())
       cant+=d.getCantidad();
     }
    }
   }
   cout<<c.getRazonSocial()<<": "<<cant<<"\n";
   general+=cant;
  }
 }
 cout<<"TOTAL RECIBIDO: "<<general<<"\n";
}
void InformesManager::ubicaciones() {
 Fecha desde=pedirFecha("Desde"),hasta=pedirFecha("Hasta");
 if(desde.comparar(hasta)>0){
  cout<<"Rango de fechas incorrecto.\n";
  return;
 }
 int n=_archivoProducto.cantidad();
 Producto *productos=new(std::nothrow) Producto[n];
 int *totales=new(std::nothrow) int[n]();
 if(n>0&&(productos==nullptr||totales==nullptr)){
  delete[] productos;
  delete[] totales;
  cout<<"No hay memoria disponible.\n";
  return;
 }
 int grupos=0;
 for(int i=0;i<n;i++){
  Producto pr;
  if(!_archivoProducto.leer(i,pr)||pr.getEliminado())continue;
  bool yaExiste=false;
  for(int j=0;j<grupos;j++)
   if(productos[j].getIdSucursal()==pr.getIdSucursal()&&
      strcmp(productos[j].getUbicacion(),pr.getUbicacion())==0)
    yaExiste=true;
  if(!yaExiste)productos[grupos++]=pr;
 }
 for(int i=0;i<_archivoDetallePicking.cantidad();i++){
  DetallePicking dp;
  Picking pi;
  Producto pr;
  if(!_archivoDetallePicking.leer(i,dp))continue;
  int pos=_archivoPicking.buscarPorId(dp.getIdPicking());
  if(pos<0||!_archivoPicking.leer(pos,pi)||
     pi.getEstado()!=Picking::CONFIRMADO||
     pi.getFechaFin().comparar(desde)<0||
     pi.getFechaFin().comparar(hasta)>0)continue;
  pos=_archivoProducto.buscarPorId(dp.getIdProducto());
  if(pos<0||!_archivoProducto.leer(pos,pr)||pr.getEliminado())continue;
  for(int j=0;j<grupos;j++){
   if(productos[j].getIdSucursal()==pr.getIdSucursal()&&
      strcmp(productos[j].getUbicacion(),pr.getUbicacion())==0){
    totales[j]+=dp.getCantidad();
    break;
   }
  }
 }
 for(int i=0;i<grupos-1;i++){
  int pos=i;
  for(int j=i+1;j<grupos;j++)
   if(totales[j]>totales[pos])pos=j;
  if(pos!=i){
   int aux=totales[i];totales[i]=totales[pos];totales[pos]=aux;
   Producto pr=productos[i];productos[i]=productos[pos];productos[pos]=pr;
  }
 }
 cout<<"\nUNIDADES PICKEADAS POR UBICACION\n";
 cout<<"SUCURSAL | UBICACION | UNIDADES\n";
 for(int i=0;i<grupos;i++){
  if(totales[i]>0)
   cout<<productos[i].getIdSucursal()<<" | "
       <<productos[i].getUbicacion()<<" | "<<totales[i]<<"\n";
 }
 delete[] totales;
 delete[] productos;
}
