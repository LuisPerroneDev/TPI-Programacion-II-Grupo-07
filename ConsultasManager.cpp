#include <iostream>
#include <cstring>
#include "ConsultasManager.h"
#include "Utilidades.h"

using namespace std;

void ConsultasManager::productosAvanzada() {
 int op=pedirEntero("Producto: 1-SKU / 2-Descripcion / 3-Estado de stock: ");
 if(op<1||op>3)return;
 char texto[80]={};
 int estado=-1;
 if(op==1)pedirTexto("SKU: ",texto,80);
 if(op==2)pedirTexto("Descripcion (contiene): ",texto,80);
 if(op==3)estado=pedirEntero("Estado 1-Disponible / 2-Sin stock / 3-Bloqueado: ");
 int hallados=0;
 Producto p;
 for(int i=0;i<_archivoProducto.cantidad();i++){
  if(!_archivoProducto.leer(i,p)||p.getEliminado())continue;
  bool cumple=false;
  if(op==1)cumple=strcmp(p.getSku(),texto)==0;
  else if(op==2)cumple=strstr(p.getDescripcion(),texto)!=nullptr;
  else cumple=p.getEstadoProducto()==estado;
  if(cumple){
   _productos.mostrar(p);
   hallados++;
  }
 }
 if(!hallados)cout<<"No se encontraron productos.\n";
}
void ConsultasManager::stock() {
 int op=pedirEntero("Stock: 1-Por SKU / 2-Por situacion: ");
 char sku[40]={};
 int estado=0;
 if(op==1)pedirTexto("SKU: ",sku,40);
 else if(op==2)
  estado=pedirEntero("Situacion 1-Disponible,2-Sin stock,3-Bloqueado: ");
 else return;
 int hallados=0;
 Producto p;
 for(int i=0;i<_archivoProducto.cantidad();i++){
  if(!_archivoProducto.leer(i,p)||p.getEliminado())continue;
  bool coincide=op==1?
   strcmp(p.getSku(),sku)==0:
   p.getEstadoProducto()==estado;
  if(coincide){
   cout<<p.getSku()<<" | "<<p.getDescripcion()
       <<" | Stock total "<<p.getStock()
       <<" | Bloqueado "<<p.getStockBloqueado()
       <<" | Disponible "<<p.getStockDisponible()<<"\n";
   hallados++;
  }
 }
 if(!hallados)cout<<"No se encontraron coincidencias.\n";
}
void ConsultasManager::pedidosAvanzada() {
 int op=pedirEntero("Pedidos: 1-Numero / 2-Cliente / 3-Rango de fechas / 4-Estado: ");
 if(op<1||op>4)return;
 int numero=0,estado=0;
 Fecha desde,hasta;
 if(op==1)numero=pedirEntero("Numero de pedido: ");
 if(op==2)numero=pedirEntero("ID cliente: ");
 if(op==3){
  desde=pedirFecha("Desde");
  hasta=pedirFecha("Hasta");
  if(desde.comparar(hasta)>0){
   cout<<"Rango invalido.\n";return;
  }
 }
 if(op==4)
  estado=pedirEntero("Estado 0-Recibido,1-En preparacion,2-Picking,3-Packing,4-Preparado,5-Despachado,6-Entregado: ");
 int hallados=0;
 Pedido p;
 for(int i=0;i<_archivoPedido.cantidad();i++){
  if(!_archivoPedido.leer(i,p)||p.getEliminado())continue;
  bool coincide=op==1?p.getIdPedido()==numero:
   op==2?p.getIdCliente()==numero:
   op==3?p.getFecha().comparar(desde)>=0&&
      p.getFecha().comparar(hasta)<=0:
      p.getEstado()==estado;
  if(coincide){
   _pedidos.mostrar(p);
   hallados++;
  }
 }
 if(!hallados)cout<<"No se encontraron pedidos.\n";
}
void ConsultasManager::recepcionesAvanzada() {
 int op=pedirEntero("Recepciones: 1-Numero / 2-Rango de fechas / 3-Estado: ");
 if(op<1||op>3)return;
 int numero=0;
 Fecha desde,hasta;
 if(op==1)numero=pedirEntero("Numero de recepcion: ");
 if(op==2){
  desde=pedirFecha("Desde");
  hasta=pedirFecha("Hasta");
  if(desde.comparar(hasta)>0){
   cout<<"Rango invalido.\n";return;
  }
 }
 if(op==3)numero=pedirEntero("Estado 0-Pendiente / 1-Confirmada: ");
 int hallados=0;
 Recepcion r;
 for(int i=0;i<_archivoRecepcion.cantidad();i++){
  if(!_archivoRecepcion.leer(i,r)||r.getEliminado())continue;
  bool coincide=op==1?r.getIdRecepcion()==numero:
   op==2?(r.getFecha().comparar(desde)>=0&&
          r.getFecha().comparar(hasta)<=0):
         r.getEstado()==numero;
  if(coincide){
   _recepciones.mostrar(r);
   hallados++;
  }
 }
 if(!hallados)cout<<"No se encontraron recepciones.\n";
}
