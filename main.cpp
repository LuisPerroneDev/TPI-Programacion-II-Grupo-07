#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdio>
#include <new>
#include <limits>
#include "Fecha.h"
#include "Archivo.h"
#include "Cliente.h"
#include "Sucursal.h"
#include "Producto.h"
#include "Recepcion.h"
#include "DetalleRecepcion.h"
#include "Pedido.h"
#include "DetallePedido.h"
#include "Picking.h"
#include "DetallePicking.h"
#include "Paquete.h"
#include "DetallePaquete.h"
#include "Chofer.h"
#include "Vehiculo.h"
#include "Entrega.h"
using namespace std;

    //Fragmento 1: clientes, sucursales y productos

int pedirEntero(const char *texto){
 int n;
 while(true){
  cout<<texto;
  if(cin>>n)return n;
  if(cin.eof())return 0;
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(),'\n');
  cout<<"Valor invalido.\n";
 }
}
float pedirReal(const char *texto){
 float n;
 while(true){
  cout<<texto;
  if(cin>>n)return n;
  if(cin.eof())return 0.0f;
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(),'\n');
  cout<<"Valor invalido.\n";
 }
}
void pedirTexto(const char *titulo,char *destino,int capacidad){
 cout<<titulo;
 cin>>ws;
 cin.getline(destino,capacidad);
 if(cin.fail()){
  cin.clear();
  cin.ignore(numeric_limits<streamsize>::max(),'\n');
 }
}
Fecha pedirFecha(const char *titulo){
 Fecha f;
 do{
  cout<<titulo<<"\n";
  int d=pedirEntero("Dia: ");
  int m=pedirEntero("Mes: ");
  int a=pedirEntero("Anio: ");
  f.establecer(d,m,a);
  if(!f.esValida())cout<<"Fecha invalida.\n";
 }while(!f.esValida());
 return f;
}
void mostrarFecha(const Fecha &f){
 cout<<f.getDia()<<'/'<<f.getMes()<<'/'<<f.getAnio();
}

Archivo archivoCliente("Clientes.dat",sizeof(Cliente));

void mostrarCliente(const Cliente &r){
 cout<<"[Cliente] ";
 cout<<"idCliente="<<r.getIdCliente()<<" ";
 cout<<"razonSocial="<<r.getRazonSocial()<<" ";
 cout<<"cuit="<<r.getCuit()<<" ";
 cout<<"telefono="<<r.getTelefono()<<" ";
 cout<<"email="<<r.getEmail()<<" ";
 cout<<"domicilio="<<r.getDomicilio()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<" ";
 cout<<"\n";
}
void listarCliente(){
 int n=archivoCliente.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Cliente *v=new(std::nothrow) Cliente[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Cliente r;
  if(archivoCliente.leer(i,&r)&&!r.getEliminado())
   v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++){
   if(strcmp(v[j].getRazonSocial(),v[pos].getRazonSocial())<0)
    pos=j;
  }
  if(pos!=i){
   Cliente aux=v[i];
   v[i]=v[pos];
   v[pos]=aux;
  }
 }
 cout<<"\n--- CLIENTES ORDENADOS POR RAZON SOCIAL ---\n";
 if(cant==0)cout<<"No hay registros activos.\n";
 for(int i=0;i<cant;i++)mostrarCliente(v[i]);
 delete[] v;
}
bool existeCliente(int id){
 Cliente r;
 int pos=0;
 return archivoCliente.buscarPorId(id,pos,&r);
}
void cargarCamposCliente(Cliente &r,bool modificar){
 (void)modificar;
 {char v[50];pedirTexto("razonSocial: ",v,50);r.setRazonSocial(v);}
 {char v[14];pedirTexto("cuit: ",v,14);r.setCuit(v);}
 {char v[20];pedirTexto("telefono: ",v,20);r.setTelefono(v);}
 {char v[50];pedirTexto("email: ",v,50);r.setEmail(v);}
 {char v[100];pedirTexto("domicilio: ",v,100);r.setDomicilio(v);}
}
void altaCliente(){
 Cliente r;
 int id=pedirEntero("idCliente: ");
 if(id<=0||existeCliente(id)){
  cout<<"ID invalido o duplicado.\n";
  return;
 }
 r.setIdCliente(id);
 cargarCamposCliente(r,false);
 cout<<(archivoCliente.guardar(&r)?"Registro guardado.\n":"Error al guardar.\n");
}
void consultaCliente(){
 int id=pedirEntero("ID a consultar: "),pos;
 Cliente r;
 if(archivoCliente.buscarPorId(id,pos,&r))mostrarCliente(r);
 else cout<<"No encontrado.\n";
}
void bajaCliente(){
 int id=pedirEntero("ID a eliminar: "),pos;
 Cliente r;
 if(!archivoCliente.buscarPorId(id,pos,&r)||r.getEliminado()){
  cout<<"No encontrado.\n";
  return;
 }
 r.setEliminado(true);
 cout<<(archivoCliente.modificar(pos,&r)?"Baja logica realizada.\n":"Error.\n");
}
void menuCliente(){
 int op;
 do{
  cout<<"\n--- CLIENTE ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:altaCliente();break;
   case 2:listarCliente();break;
   case 3:consultaCliente();break;
   case 4:bajaCliente();break;
  }
 }while(op!=0);
}

Archivo archivoSucursal("Sucursales.dat",sizeof(Sucursal));

void mostrarSucursal(const Sucursal &r){
 cout<<"[Sucursal] ";
 cout<<"idSucursal="<<r.getIdSucursal()<<" ";
 cout<<"nombre="<<r.getNombre()<<" ";
 cout<<"direccion="<<r.getDireccion()<<" ";
 cout<<"localidad="<<r.getLocalidad()<<" ";
 cout<<"provincia="<<r.getProvincia()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void listarSucursal(){
 int n=archivoSucursal.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Sucursal *v=new(std::nothrow) Sucursal[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Sucursal r;
  if(archivoSucursal.leer(i,&r)&&!r.getEliminado())
   v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++)
   if(v[j].getIdSucursal()<v[pos].getIdSucursal())pos=j;
  if(pos!=i){
   Sucursal aux=v[i];
   v[i]=v[pos];
   v[pos]=aux;
  }
 }
 cout<<"\n--- SUCURSALES ---\n";
 for(int i=0;i<cant;i++)mostrarSucursal(v[i]);
 delete[] v;
}
bool existeSucursal(int id){
 Sucursal r;
 int pos=0;
 return archivoSucursal.buscarPorId(id,pos,&r);
}
void cargarCamposSucursal(Sucursal &r,bool modificar){
 (void)modificar;
 {char v[50];pedirTexto("nombre: ",v,50);r.setNombre(v);}
 {char v[100];pedirTexto("direccion: ",v,100);r.setDireccion(v);}
 {char v[50];pedirTexto("localidad: ",v,50);r.setLocalidad(v);}
 {char v[50];pedirTexto("provincia: ",v,50);r.setProvincia(v);}
}
void altaSucursal(){
 Sucursal r;
 int id=pedirEntero("idSucursal: ");
 if(id<=0||existeSucursal(id)){
  cout<<"ID invalido o duplicado.\n";
  return;
 }
 r.setIdSucursal(id);
 cargarCamposSucursal(r,false);
 cout<<(archivoSucursal.guardar(&r)?"Registro guardado.\n":"Error al guardar.\n");
}
void consultaSucursal(){
 int id=pedirEntero("ID a consultar: "),pos;
 Sucursal r;
 if(archivoSucursal.buscarPorId(id,pos,&r))mostrarSucursal(r);
 else cout<<"No encontrado.\n";
}
void bajaSucursal(){
 int id=pedirEntero("ID a eliminar: "),pos;
 Sucursal r;
 if(!archivoSucursal.buscarPorId(id,pos,&r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 r.setEliminado(true);
 cout<<(archivoSucursal.modificar(pos,&r)?"Baja logica realizada.\n":"Error.\n");
}
void menuSucursal(){
 int op;
 do{
  cout<<"\n--- SUCURSAL ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:altaSucursal();break;
   case 2:listarSucursal();break;
   case 3:consultaSucursal();break;
   case 4:bajaSucursal();break;
  }
 }while(op!=0);
}

Archivo archivoProducto("Productos.dat",sizeof(Producto));

void mostrarProducto(const Producto &r){
 cout<<"[Producto] ";
 cout<<"idProducto="<<r.getIdProducto()<<" ";
 cout<<"idCliente="<<r.getIdCliente()<<" ";
 cout<<"idSucursal="<<r.getIdSucursal()<<" ";
 cout<<"sku="<<r.getSku()<<" ";
 cout<<"descripcion="<<r.getDescripcion()<<" ";
 cout<<"stock="<<r.getStock()<<" ";
 cout<<"ubicacion="<<r.getUbicacion()<<" ";
 cout<<"stockBloqueado="<<r.getStockBloqueado()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void listarProducto(){
 int n=archivoProducto.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 int tipo=pedirEntero("Orden 1-SKU / 2-Descripcion / 3-Stock: ");
 if(tipo!=1&&tipo!=2&&tipo!=3)tipo=1;
 Producto *v=new(std::nothrow) Producto[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Producto r;
  if(archivoProducto.leer(i,&r)&&!r.getEliminado())
   v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++){
   const Producto &a=v[j],&b=v[pos];
   bool menor=(tipo==2 ?
     strcmp(a.getDescripcion(),b.getDescripcion())<0 :
     tipo==3 ? a.getStock()>b.getStock() :
     strcmp(a.getSku(),b.getSku())<0);
   if(menor)pos=j;
  }
  if(pos!=i){
   Producto aux=v[i];
   v[i]=v[pos];
   v[pos]=aux;
  }
 }
 cout<<"\n--- PRODUCTOS ---\n";
 for(int i=0;i<cant;i++)mostrarProducto(v[i]);
 delete[] v;
}
bool existeProducto(int id){
 Producto r;
 int pos=0;
 return archivoProducto.buscarPorId(id,pos,&r);
}
void cargarCamposProducto(Producto &r,bool modificar){
 r.setIdCliente(pedirEntero("idCliente: "));
 r.setIdSucursal(pedirEntero("idSucursal: "));
 {char v[20];pedirTexto("sku: ",v,20);r.setSku(v);}
 {char v[50];pedirTexto("descripcion: ",v,50);r.setDescripcion(v);}
 if(!modificar)r.setStock(0);
 {char v[20];pedirTexto("ubicacion: ",v,20);r.setUbicacion(v);}
 if(!modificar)r.setStockBloqueado(0);
}
void altaProducto(){
 Producto r;
 int id=pedirEntero("idProducto: ");
 if(id<=0||existeProducto(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdProducto(id);
 cargarCamposProducto(r,false);
 if(!existeCliente(r.getIdCliente())||!existeSucursal(r.getIdSucursal())){
  cout<<"Cliente o sucursal inexistente.\n";return;
 }
 for(int i=0;i<archivoProducto.cantidad();i++){
  Producto otro;
  if(archivoProducto.leer(i,&otro)&&
   otro.getIdCliente()==r.getIdCliente()&&
   otro.getIdSucursal()==r.getIdSucursal()&&
   strcmp(otro.getSku(),r.getSku())==0){
   cout<<"El SKU ya existe para ese cliente y sucursal.\n";
   return;
  }
 }
 cout<<(archivoProducto.guardar(&r)?"Registro guardado.\n":"Error al guardar.\n");
}
void consultaProducto(){
 int id=pedirEntero("ID a consultar: "),pos;
 Producto r;
 if(archivoProducto.buscarPorId(id,pos,&r))mostrarProducto(r);
 else cout<<"No encontrado.\n";
}
void bajaProducto(){
 int id=pedirEntero("ID a eliminar: "),pos;
 Producto r;
 if(!archivoProducto.buscarPorId(id,pos,&r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 r.setEliminado(true);
 cout<<(archivoProducto.modificar(pos,&r)?"Baja logica realizada.\n":"Error.\n");
}
void menuProducto(){
 int op;
 do{
  cout<<"\n--- PRODUCTO ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:altaProducto();break;
   case 2:listarProducto();break;
   case 3:consultaProducto();break;
   case 4:bajaProducto();break;
  }
 }while(op!=0);
}

//Fragmento 2: recepciones y pedidos


Archivo archivoRecepcion("Recepciones.dat",sizeof(Recepcion));

void mostrarRecepcion(const Recepcion &r){
 cout<<"[Recepcion] ";
 cout<<"idRecepcion="<<r.getIdRecepcion()<<" ";
 cout<<"idCliente="<<r.getIdCliente()<<" ";
 cout<<"idSucursal="<<r.getIdSucursal()<<" ";
 cout<<"fecha=";mostrarFecha(r.getFecha());cout<<" ";
 cout<<"estado="<<r.getEstado()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void listarRecepcion(){
 int n=archivoRecepcion.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Recepcion *v=new(std::nothrow) Recepcion[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Recepcion r;
  if(archivoRecepcion.leer(i,&r)&&!r.getEliminado())
   v[cant++]=r;
 }
 for(int i=0;i<cant-1;i++){
  int pos=i;
  for(int j=i+1;j<cant;j++){
   if(v[j].getFecha().comparar(v[pos].getFecha())<0)
    pos=j;
  }
  if(pos!=i){
   Recepcion aux=v[i];v[i]=v[pos];v[pos]=aux;
  }
 }
 cout<<"\n--- RECEPCIONES ---\n";
 for(int i=0;i<cant;i++)mostrarRecepcion(v[i]);
 delete[] v;
}
bool existeRecepcion(int id){
 Recepcion r;int pos=0;
 return archivoRecepcion.buscarPorId(id,pos,&r);
}
void cargarCamposRecepcion(Recepcion &r,bool modificar){
 r.setIdCliente(pedirEntero("idCliente: "));
 r.setIdSucursal(pedirEntero("idSucursal: "));
 r.setFecha(pedirFecha("fecha:"));
 if(!modificar)r.setEstado(0);
}
void altaRecepcion(){
 Recepcion r;
 int id=pedirEntero("idRecepcion: ");
 if(id<=0||existeRecepcion(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdRecepcion(id);
 cargarCamposRecepcion(r,false);
 if(!existeCliente(r.getIdCliente())||!existeSucursal(r.getIdSucursal())){
  cout<<"Cliente o sucursal inexistente.\n";return;
 }
 cout<<(archivoRecepcion.guardar(&r)?"Registro guardado.\n":"Error al guardar.\n");
}
void consultaRecepcion(){
 int id=pedirEntero("ID a consultar: "),pos;
 Recepcion r;
 if(archivoRecepcion.buscarPorId(id,pos,&r))mostrarRecepcion(r);
 else cout<<"No encontrado.\n";
}
void bajaRecepcion(){
 int id=pedirEntero("ID a eliminar: "),pos;
 Recepcion r;
 if(!archivoRecepcion.buscarPorId(id,pos,&r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 r.setEliminado(true);
 cout<<(archivoRecepcion.modificar(pos,&r)?"Baja logica realizada.\n":"Error.\n");
}
void menuRecepcion(){
 int op;
 do{
  cout<<"\n--- RECEPCION ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:altaRecepcion();break;
   case 2:listarRecepcion();break;
   case 3:consultaRecepcion();break;
   case 4:bajaRecepcion();break;
  }
 }while(op!=0);
}

Archivo archivoDetalleRecepcion("DetalleRecepciones.dat",sizeof(DetalleRecepcion));

void mostrarDetalleRecepcion(const DetalleRecepcion &r){
 cout<<"[DetalleRecepcion] ";
 cout<<"idRecepcion="<<r.getIdRecepcion()<<" ";
 cout<<"idProducto="<<r.getIdProducto()<<" ";
 cout<<"cantidad="<<r.getCantidad()<<"\n";
}
void listarDetalleRecepcion(){
 DetalleRecepcion reg;
 int n=archivoDetalleRecepcion.cantidad();
 for(int i=0;i<n;i++)
  if(archivoDetalleRecepcion.leer(i,&reg))mostrarDetalleRecepcion(reg);
}
bool existeDetalleRecepcion(int id){
 DetalleRecepcion r;int pos=0;
 return archivoDetalleRecepcion.buscarPorId(id,pos,&r);
}
void cargarCamposDetalleRecepcion(DetalleRecepcion &r,bool modificar){
 (void)modificar;
 r.setIdProducto(pedirEntero("idProducto: "));
 r.setCantidad(pedirEntero("cantidad: "));
}
void consultaDetalleRecepcion(){
 int id=pedirEntero("Primera clave: ");
 DetalleRecepcion r;
 bool encontrado=false;
 for(int i=0;i<archivoDetalleRecepcion.cantidad();i++){
  if(archivoDetalleRecepcion.leer(i,&r)&&r.getIdRecepcion()==id){
   mostrarDetalleRecepcion(r);encontrado=true;
  }
 }
 if(!encontrado)cout<<"No encontrado.\n";
}
void altaDetalleRecepcion(){
 cout<<"Los detalles se cargan desde su proceso principal.\n";
}
void menuDetalleRecepcion(){
 cout<<"Los detalles se administran desde Operaciones logisticas.\n";
 listarDetalleRecepcion();
}

Archivo archivoPedido("Pedidos.dat",sizeof(Pedido));

void mostrarPedido(const Pedido &r){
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
void listarPedido(){
 int n=archivoPedido.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 int tipo=pedirEntero("Orden 1-Fecha / 2-Estado: ");
 if(tipo!=2)tipo=1;
 Pedido *v=new(std::nothrow) Pedido[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Pedido r;
  if(archivoPedido.leer(i,&r)&&!r.getEliminado())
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
 for(int i=0;i<cant;i++)mostrarPedido(v[i]);
 delete[] v;
}
bool existePedido(int id){
 Pedido r;int pos=0;
 return archivoPedido.buscarPorId(id,pos,&r);
}
void cargarCamposPedido(Pedido &r,bool modificar){
 r.setIdCliente(pedirEntero("idCliente: "));
 r.setIdSucursal(pedirEntero("idSucursal: "));
 r.setFecha(pedirFecha("fecha:"));
 {char v[50];pedirTexto("nombreDestinatario: ",v,50);r.setNombreDestinatario(v);}
 {char v[100];pedirTexto("direccionDestinatario: ",v,100);r.setDireccionDestinatario(v);}
 {char v[20];pedirTexto("telefonoDestinatario: ",v,20);r.setTelefonoDestinatario(v);}
 if(!modificar)r.setEstado(0);
}
void altaPedido(){
 Pedido r;
 int id=pedirEntero("idPedido: ");
 if(id<=0||existePedido(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdPedido(id);
 cargarCamposPedido(r,false);
 if(!existeCliente(r.getIdCliente())||!existeSucursal(r.getIdSucursal())){
  cout<<"Cliente o sucursal inexistente.\n";return;
 }
 cout<<(archivoPedido.guardar(&r)?"Registro guardado.\n":"Error al guardar.\n");
}
void consultaPedido(){
 int id=pedirEntero("ID a consultar: "),pos;
 Pedido r;
 if(archivoPedido.buscarPorId(id,pos,&r))mostrarPedido(r);
 else cout<<"No encontrado.\n";
}
void bajaPedido(){
 int id=pedirEntero("ID a eliminar: "),pos;
 Pedido r;
 if(!archivoPedido.buscarPorId(id,pos,&r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 r.setEliminado(true);
 cout<<(archivoPedido.modificar(pos,&r)?"Baja logica realizada.\n":"Error.\n");
}
void menuPedido(){
 int op;
 do{
  cout<<"\n--- PEDIDO ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:altaPedido();break;
   case 2:listarPedido();break;
   case 3:consultaPedido();break;
   case 4:bajaPedido();break;
  }
 }while(op!=0);
}

Archivo archivoDetallePedido("DetallePedidos.dat",sizeof(DetallePedido));

void mostrarDetallePedido(const DetallePedido &r){
 cout<<"[DetallePedido] ";
 cout<<"idPedido="<<r.getIdPedido()<<" ";
 cout<<"idProducto="<<r.getIdProducto()<<" ";
 cout<<"cantidad="<<r.getCantidad()<<"\n";
}
void listarDetallePedido(){
 DetallePedido reg;
 int n=archivoDetallePedido.cantidad();
 for(int i=0;i<n;i++)
  if(archivoDetallePedido.leer(i,&reg))mostrarDetallePedido(reg);
}
bool existeDetallePedido(int id){
 DetallePedido r;int pos=0;
 return archivoDetallePedido.buscarPorId(id,pos,&r);
}
void cargarCamposDetallePedido(DetallePedido &r,bool modificar){
 (void)modificar;
 r.setIdProducto(pedirEntero("idProducto: "));
 r.setCantidad(pedirEntero("cantidad: "));
}
void consultaDetallePedido(){
 int id=pedirEntero("Primera clave: ");
 DetallePedido r;
 bool encontrado=false;
 for(int i=0;i<archivoDetallePedido.cantidad();i++){
  if(archivoDetallePedido.leer(i,&r)&&r.getIdPedido()==id){
   mostrarDetallePedido(r);encontrado=true;
  }
 }
 if(!encontrado)cout<<"No encontrado.\n";
}
void altaDetallePedido(){
 cout<<"Los detalles se cargan desde su proceso principal.\n";
}
void menuDetallePedido(){
 cout<<"Los detalles se administran desde Operaciones logisticas.\n";
 listarDetallePedido();
}

//Fragmento 3: picking y paquetes


Archivo archivoPicking("Picking.dat",sizeof(Picking));

void mostrarPicking(const Picking &r){
 cout<<"[Picking] ";
 cout<<"idPicking="<<r.getIdPicking()<<" ";
 cout<<"idPedido="<<r.getIdPedido()<<" ";
 cout<<"fechaInicio=";mostrarFecha(r.getFechaInicio());cout<<" ";
 cout<<"fechaFin=";mostrarFecha(r.getFechaFin());cout<<" ";
 cout<<"estado="<<r.getEstado()<<"\n";
}
void listarPicking(){
 int n=archivoPicking.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Picking *v=new(std::nothrow) Picking[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Picking r;
  if(archivoPicking.leer(i,&r))v[cant++]=r;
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
 for(int i=0;i<cant;i++)mostrarPicking(v[i]);
 delete[] v;
}
bool existePicking(int id){
 Picking r;int pos=0;
 return archivoPicking.buscarPorId(id,pos,&r);
}
void cargarCamposPicking(Picking &r,bool modificar){
 r.setIdPedido(pedirEntero("idPedido: "));
 r.setFechaInicio(pedirFecha("fechaInicio:"));
 if(!modificar)r.setFechaFin(Fecha());
 if(!modificar)r.setEstado(0);
}
void altaPicking(){
 Picking r;
 int id=pedirEntero("idPicking: ");
 if(id<=0||existePicking(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdPicking(id);
 cargarCamposPicking(r,false);
 if(!existePedido(r.getIdPedido())){
  cout<<"Pedido inexistente.\n";return;
 }
 cout<<(archivoPicking.guardar(&r)?"Registro guardado.\n":"Error al guardar.\n");
}
void consultaPicking(){
 int id=pedirEntero("ID a consultar: "),pos;
 Picking r;
 if(archivoPicking.buscarPorId(id,pos,&r))mostrarPicking(r);
 else cout<<"No encontrado.\n";
}
void menuPicking(){
 int op;
 do{
  cout<<"\n--- PICKING ---\n1 Alta\n2 Listar\n3 Consultar\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:altaPicking();break;
   case 2:listarPicking();break;
   case 3:consultaPicking();break;
  }
 }while(op!=0);
}

Archivo archivoDetallePicking("DetallePicking.dat",sizeof(DetallePicking));

void mostrarDetallePicking(const DetallePicking &r){
 cout<<"[DetallePicking] ";
 cout<<"idPicking="<<r.getIdPicking()<<" ";
 cout<<"idProducto="<<r.getIdProducto()<<" ";
 cout<<"cantidad="<<r.getCantidad()<<"\n";
}
void listarDetallePicking(){
 DetallePicking reg;
 int n=archivoDetallePicking.cantidad();
 for(int i=0;i<n;i++)
  if(archivoDetallePicking.leer(i,&reg))mostrarDetallePicking(reg);
}
bool existeDetallePicking(int id){
 DetallePicking r;int pos=0;
 return archivoDetallePicking.buscarPorId(id,pos,&r);
}
void cargarCamposDetallePicking(DetallePicking &r,bool modificar){
 (void)modificar;
 r.setIdProducto(pedirEntero("idProducto: "));
 r.setCantidad(pedirEntero("cantidad: "));
}
void consultaDetallePicking(){
 int id=pedirEntero("Primera clave: ");
 DetallePicking r;
 bool encontrado=false;
 for(int i=0;i<archivoDetallePicking.cantidad();i++){
  if(archivoDetallePicking.leer(i,&r)&&r.getIdPicking()==id){
   mostrarDetallePicking(r);encontrado=true;
  }
 }
 if(!encontrado)cout<<"No encontrado.\n";
}
void altaDetallePicking(){
 cout<<"Los detalles se cargan desde su proceso principal.\n";
}
void menuDetallePicking(){
 cout<<"Los detalles se administran desde Operaciones logisticas.\n";
 listarDetallePicking();
}

Archivo archivoPaquete("Paquetes.dat",sizeof(Paquete));

void mostrarPaquete(const Paquete &r){
 cout<<"[Paquete] ";
 cout<<"idPaquete="<<r.getIdPaquete()<<" ";
 cout<<"idPedido="<<r.getIdPedido()<<" ";
 cout<<"numeroBulto="<<r.getNumeroBulto()<<" ";
 cout<<"peso="<<r.getPeso()<<" ";
 cout<<"estado="<<r.getEstado()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void listarPaquete(){
 int n=archivoPaquete.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Paquete *v=new(std::nothrow) Paquete[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Paquete r;
  if(archivoPaquete.leer(i,&r)&&!r.getEliminado())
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
 for(int i=0;i<cant;i++)mostrarPaquete(v[i]);
 delete[] v;
}
bool existePaquete(int id){
 Paquete r;int pos=0;
 return archivoPaquete.buscarPorId(id,pos,&r);
}
void cargarCamposPaquete(Paquete &r,bool modificar){
 r.setIdPedido(pedirEntero("idPedido: "));
 r.setNumeroBulto(pedirEntero("numeroBulto: "));
 r.setPeso(pedirReal("peso: "));
 if(!modificar)r.setEstado(0);
}
void altaPaquete(){
 Paquete r;
 int id=pedirEntero("idPaquete: ");
 if(id<=0||existePaquete(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdPaquete(id);
 cargarCamposPaquete(r,false);
 if(!existePedido(r.getIdPedido())){
  cout<<"Pedido inexistente.\n";return;
 }
 cout<<(archivoPaquete.guardar(&r)?"Registro guardado.\n":"Error al guardar.\n");
}
void consultaPaquete(){
 int id=pedirEntero("ID a consultar: "),pos;
 Paquete r;
 if(archivoPaquete.buscarPorId(id,pos,&r))mostrarPaquete(r);
 else cout<<"No encontrado.\n";
}
void bajaPaquete(){
 int id=pedirEntero("ID a eliminar: "),pos;
 Paquete r;
 if(!archivoPaquete.buscarPorId(id,pos,&r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 r.setEliminado(true);
 cout<<(archivoPaquete.modificar(pos,&r)?"Baja logica realizada.\n":"Error.\n");
}
void menuPaquete(){
 int op;
 do{
  cout<<"\n--- PAQUETE ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:altaPaquete();break;
   case 2:listarPaquete();break;
   case 3:consultaPaquete();break;
   case 4:bajaPaquete();break;
  }
 }while(op!=0);
}

Archivo archivoDetallePaquete("DetallePaquetes.dat",sizeof(DetallePaquete));

void mostrarDetallePaquete(const DetallePaquete &r){
 cout<<"[DetallePaquete] ";
 cout<<"idPaquete="<<r.getIdPaquete()<<" ";
 cout<<"idProducto="<<r.getIdProducto()<<" ";
 cout<<"cantidad="<<r.getCantidad()<<"\n";
}
void listarDetallePaquete(){
 DetallePaquete reg;
 int n=archivoDetallePaquete.cantidad();
 for(int i=0;i<n;i++)
  if(archivoDetallePaquete.leer(i,&reg))mostrarDetallePaquete(reg);
}
bool existeDetallePaquete(int id){
 DetallePaquete r;int pos=0;
 return archivoDetallePaquete.buscarPorId(id,pos,&r);
}
void cargarCamposDetallePaquete(DetallePaquete &r,bool modificar){
 (void)modificar;
 r.setIdProducto(pedirEntero("idProducto: "));
 r.setCantidad(pedirEntero("cantidad: "));
}
void consultaDetallePaquete(){
 int id=pedirEntero("Primera clave: ");
 DetallePaquete r;
 bool encontrado=false;
 for(int i=0;i<archivoDetallePaquete.cantidad();i++){
  if(archivoDetallePaquete.leer(i,&r)&&r.getIdPaquete()==id){
   mostrarDetallePaquete(r);encontrado=true;
  }
 }
 if(!encontrado)cout<<"No encontrado.\n";
}
void altaDetallePaquete(){
 cout<<"Los detalles se cargan desde su proceso principal.\n";
}
void menuDetallePaquete(){
 cout<<"Los detalles se administran desde Operaciones logisticas.\n";
 listarDetallePaquete();
}

//Fragmento 4: choferes, vehículos y entregas


Archivo archivoChofer("Choferes.dat",sizeof(Chofer));

void mostrarChofer(const Chofer &r){
 cout<<"[Chofer] ";
 cout<<"idChofer="<<r.getIdChofer()<<" ";
 cout<<"dni="<<r.getDni()<<" ";
 cout<<"nombre="<<r.getNombre()<<" ";
 cout<<"apellido="<<r.getApellido()<<" ";
 cout<<"telefono="<<r.getTelefono()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void listarChofer(){
 int n=archivoChofer.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Chofer *v=new(std::nothrow) Chofer[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Chofer r;
  if(archivoChofer.leer(i,&r)&&!r.getEliminado())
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
 for(int i=0;i<cant;i++)mostrarChofer(v[i]);
 delete[] v;
}
bool existeChofer(int id){
 Chofer r;int pos=0;
 return archivoChofer.buscarPorId(id,pos,&r);
}
void cargarCamposChofer(Chofer &r,bool modificar){
 (void)modificar;
 r.setDni(pedirEntero("dni: "));
 {char v[30];pedirTexto("nombre: ",v,30);r.setNombre(v);}
 {char v[30];pedirTexto("apellido: ",v,30);r.setApellido(v);}
 {char v[20];pedirTexto("telefono: ",v,20);r.setTelefono(v);}
}
void altaChofer(){
 Chofer r;
 int id=pedirEntero("idChofer: ");
 if(id<=0||existeChofer(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdChofer(id);
 cargarCamposChofer(r,false);
 cout<<(archivoChofer.guardar(&r)?"Registro guardado.\n":"Error al guardar.\n");
}
void consultaChofer(){
 int id=pedirEntero("ID a consultar: "),pos;
 Chofer r;
 if(archivoChofer.buscarPorId(id,pos,&r))mostrarChofer(r);
 else cout<<"No encontrado.\n";
}
void bajaChofer(){
 int id=pedirEntero("ID a eliminar: "),pos;
 Chofer r;
 if(!archivoChofer.buscarPorId(id,pos,&r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 r.setEliminado(true);
 cout<<(archivoChofer.modificar(pos,&r)?"Baja logica realizada.\n":"Error.\n");
}
void menuChofer(){
 int op;
 do{
  cout<<"\n--- CHOFER ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:altaChofer();break;
   case 2:listarChofer();break;
   case 3:consultaChofer();break;
   case 4:bajaChofer();break;
  }
 }while(op!=0);
}

Archivo archivoVehiculo("Vehiculos.dat",sizeof(Vehiculo));

void mostrarVehiculo(const Vehiculo &r){
 cout<<"[Vehiculo] ";
 cout<<"idVehiculo="<<r.getIdVehiculo()<<" ";
 cout<<"patente="<<r.getPatente()<<" ";
 cout<<"marca="<<r.getMarca()<<" ";
 cout<<"modelo="<<r.getModelo()<<" ";
 cout<<"capacidadCarga="<<r.getCapacidadCarga()<<" ";
 cout<<"disponible="<<r.getDisponible()<<" ";
 cout<<"eliminado="<<r.getEliminado()<<"\n";
}
void listarVehiculo(){
 int n=archivoVehiculo.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Vehiculo *v=new(std::nothrow) Vehiculo[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Vehiculo r;
  if(archivoVehiculo.leer(i,&r)&&!r.getEliminado())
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
 for(int i=0;i<cant;i++)mostrarVehiculo(v[i]);
 delete[] v;
}
bool existeVehiculo(int id){
 Vehiculo r;int pos=0;
 return archivoVehiculo.buscarPorId(id,pos,&r);
}
void cargarCamposVehiculo(Vehiculo &r,bool modificar){
 (void)modificar;
 {char v[10];pedirTexto("patente: ",v,10);r.setPatente(v);}
 {char v[30];pedirTexto("marca: ",v,30);r.setMarca(v);}
 {char v[30];pedirTexto("modelo: ",v,30);r.setModelo(v);}
 r.setCapacidadCarga(pedirReal("capacidadCarga: "));
 r.setDisponible(pedirEntero("disponible (1/0): ")!=0);
}
void altaVehiculo(){
 Vehiculo r;
 int id=pedirEntero("idVehiculo: ");
 if(id<=0||existeVehiculo(id)){
  cout<<"ID invalido o duplicado.\n";return;
 }
 r.setIdVehiculo(id);
 cargarCamposVehiculo(r,false);
 cout<<(archivoVehiculo.guardar(&r)?"Registro guardado.\n":"Error al guardar.\n");
}
void consultaVehiculo(){
 int id=pedirEntero("ID a consultar: "),pos;
 Vehiculo r;
 if(archivoVehiculo.buscarPorId(id,pos,&r))mostrarVehiculo(r);
 else cout<<"No encontrado.\n";
}
void bajaVehiculo(){
 int id=pedirEntero("ID a eliminar: "),pos;
 Vehiculo r;
 if(!archivoVehiculo.buscarPorId(id,pos,&r)||r.getEliminado()){
  cout<<"No encontrado.\n";return;
 }
 r.setEliminado(true);
 cout<<(archivoVehiculo.modificar(pos,&r)?"Baja logica realizada.\n":"Error.\n");
}
void menuVehiculo(){
 int op;
 do{
  cout<<"\n--- VEHICULO ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:altaVehiculo();break;
   case 2:listarVehiculo();break;
   case 3:consultaVehiculo();break;
   case 4:bajaVehiculo();break;
  }
 }while(op!=0);
}

Archivo archivoEntrega("Entregas.dat",sizeof(Entrega));

void mostrarEntrega(const Entrega &r){
 cout<<"[Entrega] ";
 cout<<"idEntrega="<<r.getIdEntrega()<<" ";
 cout<<"idPaquete="<<r.getIdPaquete()<<" ";
 cout<<"idChofer="<<r.getIdChofer()<<" ";
 cout<<"idVehiculo="<<r.getIdVehiculo()<<" ";
 cout<<"fecha=";mostrarFecha(r.getFecha());cout<<" ";
 cout<<"estado="<<r.getEstado()<<" ";
 cout<<"motivo="<<r.getMotivo()<<"\n";
}
void listarEntrega(){
 int n=archivoEntrega.cantidad();
 if(n<=0){cout<<"No hay registros.\n";return;}
 Entrega *v=new(std::nothrow) Entrega[n];
 if(v==nullptr){cout<<"No hay memoria suficiente.\n";return;}
 int cant=0;
 for(int i=0;i<n;i++){
  Entrega r;
  if(archivoEntrega.leer(i,&r))v[cant++]=r;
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
 for(int i=0;i<cant;i++)mostrarEntrega(v[i]);
 delete[] v;
}
bool existeEntrega(int id){
 Entrega r;int pos=0;
 return archivoEntrega.buscarPorId(id,pos,&r);
}
void cargarCamposEntrega(Entrega &r,bool modificar){
 r.setIdPaquete(pedirEntero("idPaquete: "));
 r.setIdChofer(pedirEntero("idChofer: "));
 r.setIdVehiculo(pedirEntero("idVehiculo: "));
 r.setFecha(pedirFecha("fecha:"));
 if(!modificar)r.setEstado(0);
 if(!modificar)r.setMotivo("");
}
void altaEntrega(){
 cout<<"Las entregas se registran exclusivamente desde el menu Operaciones logisticas.\n";
}
void consultaEntrega(){
 int id=pedirEntero("ID a consultar: "),pos;
 Entrega r;
 if(archivoEntrega.buscarPorId(id,pos,&r))mostrarEntrega(r);
 else cout<<"No encontrado.\n";
}
void menuEntrega(){
 int op;
 do{
  cout<<"\n--- ENTREGA ---\n1 Alta\n2 Listar\n3 Consultar\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:altaEntrega();break;
   case 2:listarEntrega();break;
   case 3:consultaEntrega();break;
  }
 }while(op!=0);
}

// Estados:
// Recepcion: 0 pendiente, 1 confirmada.
// Pedido: 0 recibido, 1 en preparacion, 2 picking completado,
// 3 packing completado, 4 preparado, 5 despachado, 6 entregado.
// Picking: 0 iniciado, 1 confirmado.
// Paquete: 0 preparado, 1 despachado, 2 entregado.
// Entrega: 0 no realizada, 1 exitosa.

//Fragmento 5: operaciones logísticas


void cargarDetalleRecepcion(){
 int id=pedirEntero("Numero de recepcion: "),pos;
 Recepcion cab;
 if(!archivoRecepcion.buscarPorId(id,pos,&cab)||cab.getEliminado()||cab.getEstado()!=0){
  cout<<"Recepcion inexistente o ya confirmada.\n";return;
 }
 DetalleRecepcion reg;
 int producto=pedirEntero("ID producto: "),p;
 Producto pr;
 if(!archivoProducto.buscarPorId(producto,p,&pr)||pr.getEliminado()||
    pr.getIdCliente()!=cab.getIdCliente()||
    pr.getIdSucursal()!=cab.getIdSucursal()){
  cout<<"Producto incompatible con cliente/sucursal.\n";return;
 }
 for(int i=0;i<archivoDetalleRecepcion.cantidad();i++){
  DetalleRecepcion d;
  if(archivoDetalleRecepcion.leer(i,&d)&&
     d.getIdRecepcion()==id&&d.getIdProducto()==producto){
   cout<<"Producto ya agregado a esa recepcion.\n";return;
  }
 }
 int cant=pedirEntero("Cantidad positiva: ");
 if(cant<=0)return;
 reg.setIdRecepcion(id);
 reg.setIdProducto(producto);
 reg.setCantidad(cant);
 cout<<(archivoDetalleRecepcion.guardar(&reg)?"Detalle guardado.\n":"Error de escritura.\n");
}

void confirmarRecepcion(){
 int id=pedirEntero("Recepcion a confirmar: "),pos;
 Recepcion cab;
 if(!archivoRecepcion.buscarPorId(id,pos,&cab)||cab.getEliminado()||cab.getEstado()!=0){
  cout<<"Recepcion inexistente o confirmada.\n";return;
 }
 int detalles=0;
 for(int i=0;i<archivoDetalleRecepcion.cantidad();i++){
  DetalleRecepcion d;
  if(!archivoDetalleRecepcion.leer(i,&d)||d.getIdRecepcion()!=id)continue;
  int pp;
  Producto pr;
  if(!archivoProducto.buscarPorId(d.getIdProducto(),pp,&pr)||pr.getEliminado()){
   cout<<"Producto no disponible. Operacion detenida.\n";return;
  }
  detalles++;
 }
 if(detalles==0){
  cout<<"No hay detalles.\n";return;
 }
 for(int i=0;i<archivoDetalleRecepcion.cantidad();i++){
  DetalleRecepcion d;
  if(!archivoDetalleRecepcion.leer(i,&d)||d.getIdRecepcion()!=id)continue;
  int pp;
  Producto pr;
  if(archivoProducto.buscarPorId(d.getIdProducto(),pp,&pr)){
   pr.setStock(pr.getStock()+d.getCantidad());
   if(!archivoProducto.modificar(pp,&pr)){
    cout<<"ERROR: fallo de stock, revisar antes de reintentar.\n";
    return;
   }
  }
 }
 cab.setEstado(1);
 cout<<(archivoRecepcion.modificar(pos,&cab)?
  "Recepcion confirmada, stock actualizado.\n":
  "ERROR: fallo al confirmar cabecera. Revisar stock.\n");
}

void cargarDetallePedido(){
 int id=pedirEntero("Numero de pedido: "),pos;
 Pedido cab;
 if(!archivoPedido.buscarPorId(id,pos,&cab)||cab.getEliminado()||cab.getEstado()!=0){
  cout<<"Pedido inexistente o en proceso.\n";return;
 }
 int producto=pedirEntero("ID producto: "),pp;
 Producto pr;
 if(!archivoProducto.buscarPorId(producto,pp,&pr)||pr.getEliminado()||
    pr.getIdCliente()!=cab.getIdCliente()||
    pr.getIdSucursal()!=cab.getIdSucursal()){
  cout<<"Producto incompatible.\n";return;
 }
 for(int i=0;i<archivoDetallePedido.cantidad();i++){
  DetallePedido d;
  if(archivoDetallePedido.leer(i,&d)&&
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
 cout<<(archivoDetallePedido.guardar(&d)?"Detalle guardado.\n":"Error.\n");
}

void comenzarPicking(){
 int id=pedirEntero("Numero de picking: "),pos;
 Picking pic;
 if(!archivoPicking.buscarPorId(id,pos,&pic)||pic.getEstado()!=0){
  cout<<"Picking inexistente o confirmado.\n";return;
 }
 int pp;
 Pedido pedido;
 if(!archivoPedido.buscarPorId(pic.getIdPedido(),pp,&pedido)||
    pedido.getEliminado()||pedido.getEstado()>1){
  cout<<"Pedido no admite picking.\n";return;
 }
 for(int i=0;i<archivoDetallePicking.cantidad();i++){
  DetallePicking d;
  if(archivoDetallePicking.leer(i,&d)&&d.getIdPicking()==id){
   cout<<"El picking ya tiene detalles.\n";return;
  }
 }
 int cant=0;
 for(int i=0;i<archivoDetallePedido.cantidad();i++){
  DetallePedido d;
  if(!archivoDetallePedido.leer(i,&d)||d.getIdPedido()!=pic.getIdPedido())
   continue;
  DetallePicking dp;
  dp.setIdPicking(id);
  dp.setIdProducto(d.getIdProducto());
  dp.setCantidad(d.getCantidad());
  if(!archivoDetallePicking.guardar(&dp)){
   cout<<"Error al guardar detalles.\n";return;
  }
  cant++;
 }
 if(cant==0){
  cout<<"Pedido sin detalle.\n";return;
 }
 pedido.setEstado(1);
 archivoPedido.modificar(pp,&pedido);
 cout<<"Picking preparado con "<<cant<<" lineas.\n";
}

void confirmarPicking(){
 int id=pedirEntero("ID picking: "),pos;
 Picking pic;
 if(!archivoPicking.buscarPorId(id,pos,&pic)||pic.getEstado()!=0){
  cout<<"Picking no existe o ya confirmado.\n";return;
 }
 int pedidoPos;
 Pedido pedido;
 if(!archivoPedido.buscarPorId(pic.getIdPedido(),pedidoPos,&pedido)||
    pedido.getEliminado()||pedido.getEstado()!=1){
  cout<<"Estado del pedido incorrecto.\n";return;
 }
 int cant=0;
 for(int i=0;i<archivoDetallePicking.cantidad();i++){
  DetallePicking dp;
  if(!archivoDetallePicking.leer(i,&dp)||dp.getIdPicking()!=id)
   continue;
  int pp;
  Producto prod;
  if(!archivoProducto.buscarPorId(dp.getIdProducto(),pp,&prod)||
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
 for(int i=0;i<archivoDetallePicking.cantidad();i++){
  DetallePicking dp;
  if(!archivoDetallePicking.leer(i,&dp)||dp.getIdPicking()!=id)
   continue;
  int pp;
  Producto prod;
  if(archivoProducto.buscarPorId(dp.getIdProducto(),pp,&prod)){
   prod.setStock(prod.getStock()-dp.getCantidad());
   if(!archivoProducto.modificar(pp,&prod)){
    cout<<"ERROR al modificar stock. Revisar antes de reintentar.\n";
    return;
   }
  }
 }
 pic.setEstado(1);
 pic.setFechaFin(pedirFecha("Fecha de fin de picking"));
 if(!archivoPicking.modificar(pos,&pic)){
  cout<<"ERROR al actualizar picking.\n";return;
 }
 pedido.setEstado(2);
 archivoPedido.modificar(pedidoPos,&pedido);
 cout<<"Picking confirmado, stock descontado.\n";
}

void cargarDetallePaquete(){
 int id=pedirEntero("ID paquete: "),pos;
 Paquete pq;
 if(!archivoPaquete.buscarPorId(id,pos,&pq)||
    pq.getEliminado()||pq.getEstado()!=0){
  cout<<"Paquete no editable.\n";return;
 }
 int pedidoPos;
 Pedido pedido;
 if(!archivoPedido.buscarPorId(pq.getIdPedido(),pedidoPos,&pedido)||
    pedido.getEstado()!=2){
  cout<<"El pedido no tiene picking confirmado.\n";return;
 }
 int idProducto=pedirEntero("ID producto: ");
 int solicitado=0,empaquetado=0;
 for(int i=0;i<archivoDetallePicking.cantidad();i++){
  DetallePicking d;
  Picking pi;
  int p;
  if(archivoDetallePicking.leer(i,&d)&&
     d.getIdProducto()==idProducto&&
     archivoPicking.buscarPorId(d.getIdPicking(),p,&pi)&&
     pi.getIdPedido()==pq.getIdPedido()&&pi.getEstado()==1)
   solicitado+=d.getCantidad();
 }
 for(int i=0;i<archivoDetallePaquete.cantidad();i++){
  DetallePaquete d;
  Paquete otro;
  int op;
  if(archivoDetallePaquete.leer(i,&d)&&
     d.getIdProducto()==idProducto&&
     archivoPaquete.buscarPorId(d.getIdPaquete(),op,&otro)&&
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
 for(int i=0;i<archivoDetallePaquete.cantidad();i++){
  DetallePaquete d;
  if(archivoDetallePaquete.leer(i,&d)&&
     d.getIdPaquete()==id&&d.getIdProducto()==idProducto){
   d.setCantidad(d.getCantidad()+cantidad);
   cout<<(archivoDetallePaquete.modificar(i,&d)?
    "Detalle actualizado.\n":"Error.\n");
   return;
  }
 }
 DetallePaquete d;
 d.setIdPaquete(id);
 d.setIdProducto(idProducto);
 d.setCantidad(cantidad);
 cout<<(archivoDetallePaquete.guardar(&d)?
  "Detalle agregado.\n":"Error.\n");
}

void confirmarPacking(){
 int id=pedirEntero("Numero de pedido: "),pos;
 Pedido pedido;
 if(!archivoPedido.buscarPorId(id,pos,&pedido)||
    pedido.getEstado()!=2||pedido.getEliminado()){
  cout<<"Pedido no listo para packing.\n";return;
 }
 int bultos=0;
 for(int i=0;i<archivoPaquete.cantidad();i++){
  Paquete pq;
  if(archivoPaquete.leer(i,&pq)&&pq.getIdPedido()==id&&!pq.getEliminado())
   bultos++;
 }
 if(bultos==0){
  cout<<"No hay paquetes asociados.\n";return;
 }
 for(int i=0;i<archivoDetallePedido.cantidad();i++){
  DetallePedido d;
  if(!archivoDetallePedido.leer(i,&d)||d.getIdPedido()!=id)
   continue;
  int total=0;
  for(int j=0;j<archivoDetallePaquete.cantidad();j++){
   DetallePaquete dp;
   Paquete pq;
   int pp;
   if(archivoDetallePaquete.leer(j,&dp)&&
      dp.getIdProducto()==d.getIdProducto()&&
      archivoPaquete.buscarPorId(dp.getIdPaquete(),pp,&pq)&&
      pq.getIdPedido()==id&&!pq.getEliminado())
    total+=dp.getCantidad();
  }
  if(total!=d.getCantidad()){
   cout<<"Incompleto para producto "<<d.getIdProducto()
       <<": pedido "<<d.getCantidad()<<", embalado "<<total<<".\n";
   return;
  }
 }
 pedido.setEstado(4);
 cout<<(archivoPedido.modificar(pos,&pedido)?
  "Packing completado; pedido preparado.\n":"Error.\n");
}

void registrarEntrega(){
 int id=pedirEntero("ID entrega: ");
 if(id<=0||existeEntrega(id)){
  cout<<"ID duplicado o invalido.\n";return;
 }
 int idPq=pedirEntero("ID paquete: "),pos;
 Paquete pq;
 if(!archivoPaquete.buscarPorId(idPq,pos,&pq)||
    pq.getEliminado()||pq.getEstado()==2){
  cout<<"Paquete no disponible.\n";return;
 }
 int po;
 Pedido pedido;
 if(!archivoPedido.buscarPorId(pq.getIdPedido(),po,&pedido)||
    pedido.getEstado()<4){
  cout<<"Pedido no preparado.\n";return;
 }
 int chofer=pedirEntero("ID chofer: ");
 int vehiculo=pedirEntero("ID vehiculo: ");
 Chofer ch;
 Vehiculo ve;
 int pc,pv;
 if(!archivoChofer.buscarPorId(chofer,pc,&ch)||ch.getEliminado()||
    !archivoVehiculo.buscarPorId(vehiculo,pv,&ve)||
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
 e.setIdChofer(chofer);
 e.setIdVehiculo(vehiculo);
 e.setFecha(pedirFecha("Fecha de intento de entrega"));
 e.setEstado(resultado);
 if(resultado==0){
  char motivo[100];
  pedirTexto("Motivo: ",motivo,100);
  e.setMotivo(motivo);
 }
 if(!archivoEntrega.guardar(&e)){
  cout<<"Error al guardar entrega.\n";return;
 }
 pq.setEstado(resultado==1?2:1);
 archivoPaquete.modificar(pos,&pq);
 if(resultado==1){
  bool todos=true;
  for(int i=0;i<archivoPaquete.cantidad();i++){
   Paquete p;
   if(archivoPaquete.leer(i,&p)&&
      p.getIdPedido()==pq.getIdPedido()&&!p.getEliminado()&&p.getEstado()!=2)
    todos=false;
  }
  pedido.setEstado(todos?6:5);
 }
 else pedido.setEstado(5);
 archivoPedido.modificar(po,&pedido);
 cout<<"Intento registrado.\n";
}

void administrarStockBloqueado(){
 int id=pedirEntero("ID producto: "),pos;
 Producto p;
 if(!archivoProducto.buscarPorId(id,pos,&p)||p.getEliminado()){
  cout<<"Producto inexistente o eliminado.\n";return;
 }
 cout<<"Producto: "<<p.getSku()
     <<" | Total: "<<p.getStock()
     <<" | Bloqueado: "<<p.getStockBloqueado()
     <<" | Disponible: "<<p.getStockDisponible()<<"\n";
 int nuevo=pedirEntero("Nueva cantidad bloqueada (entre 0 y stock): ");
 if(nuevo<0||nuevo>p.getStock()){
  cout<<"No se puede bloquear mas stock del disponible fisicamente.\n";
  return;
 }
 p.setStockBloqueado(nuevo);
 cout<<(archivoProducto.modificar(pos,&p)?
  "Stock bloqueado actualizado.\n":"Error al guardar stock.\n");
}

//Fragmento 6: los nueve informes y copias de seguridad


// ---------------- INFORMES ----------------

void informePedidosMes(){
 int anio=pedirEntero("Anio: ");
 int meses[12]={};
 Pedido p;
 for(int i=0;i<archivoPedido.cantidad();i++){
  if(archivoPedido.leer(i,&p)&&!p.getEliminado()&&
     p.getFecha().getAnio()==anio)
   meses[p.getFecha().getMes()-1]++;
 }
 for(int i=0;i<12;i++)
  cout<<"Mes "<<i+1<<": "<<meses[i]<<" pedidos\n";
}

void informePedidosCliente(){
 Fecha ini=pedirFecha("Desde"),fin=pedirFecha("Hasta");
 Cliente c;
 Pedido p;
 for(int i=0;i<archivoCliente.cantidad();i++){
  if(!archivoCliente.leer(i,&c)||c.getEliminado())continue;
  int cantidad=0;
  for(int j=0;j<archivoPedido.cantidad();j++){
   if(archivoPedido.leer(j,&p)&&!p.getEliminado()&&
      p.getIdCliente()==c.getIdCliente()&&
      p.getFecha().comparar(ini)>=0&&p.getFecha().comparar(fin)<=0)
    cantidad++;
  }
  cout<<c.getRazonSocial()<<": "<<cantidad<<"\n";
 }
}

void informeProductosSalida(){
 Fecha desde=pedirFecha("Desde"),hasta=pedirFecha("Hasta");
 Producto prod;
 DetallePicking dp;
 Picking pi;
 int n=archivoProducto.cantidad();
 int *totales=new(nothrow) int[n]();
 int *indices=new(nothrow) int[n];
 if(totales==nullptr||indices==nullptr){
  delete[] totales;
  delete[] indices;
  cout<<"No hay memoria disponible.\n";
  return;
 }
 for(int i=0;i<n;i++)indices[i]=i;
 for(int i=0;i<archivoDetallePicking.cantidad();i++){
  if(!archivoDetallePicking.leer(i,&dp))continue;
  int pp;
  if(!archivoPicking.buscarPorId(dp.getIdPicking(),pp,&pi)||
     pi.getEstado()!=1||
     pi.getFechaFin().comparar(desde)<0||
     pi.getFechaFin().comparar(hasta)>0)continue;
  for(int j=0;j<n;j++){
   if(archivoProducto.leer(j,&prod)&&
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
  if(archivoProducto.leer(pos,&prod)&&
     !prod.getEliminado()&&totales[pos]>0)
   cout<<prod.getSku()<<" | "<<prod.getDescripcion()
       <<" | "<<totales[pos]<<" unidades\n";
 }
 delete[] indices;
 delete[] totales;
}

void informeInventario(){
 Producto p;
 for(int i=0;i<archivoProducto.cantidad();i++){
  if(archivoProducto.leer(i,&p)&&!p.getEliminado()){
   cout<<p.getSku()
       <<" total="<<p.getStock()
       <<" bloqueado="<<p.getStockBloqueado()
       <<" disponible="<<p.getStockDisponible()<<" ";
   cout<<(p.getStock()==0?"SIN STOCK":
          p.getStockDisponible()==0?"BLOQUEADO":"DISPONIBLE")<<"\n";
  }
 }
}

void informeStockCliente(){
 Cliente c;
 Producto p;
 for(int i=0;i<archivoCliente.cantidad();i++){
  if(archivoCliente.leer(i,&c)&&!c.getEliminado()){
   int total=0,bloqueado=0;
   for(int j=0;j<archivoProducto.cantidad();j++){
    if(archivoProducto.leer(j,&p)&&!p.getEliminado()&&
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

void informeChoferes(){
 Fecha desde=pedirFecha("Desde"),hasta=pedirFecha("Hasta");
 Chofer c;
 Entrega e;
 for(int i=0;i<archivoChofer.cantidad();i++){
  if(archivoChofer.leer(i,&c)&&!c.getEliminado()){
   int n=0;
   for(int j=0;j<archivoEntrega.cantidad();j++){
    if(archivoEntrega.leer(j,&e)&&
       e.getIdChofer()==c.getIdChofer()&&e.getEstado()==1&&
       e.getFecha().comparar(desde)>=0&&
       e.getFecha().comparar(hasta)<=0)n++;
   }
   cout<<c.getApellido()<<", "<<c.getNombre()<<": "<<n<<"\n";
  }
 }
}

void informeEfectividad(){
 Fecha desde=pedirFecha("Desde"),hasta=pedirFecha("Hasta");
 Entrega e;
 int total=0,exitos=0;
 for(int i=0;i<archivoEntrega.cantidad();i++){
  if(archivoEntrega.leer(i,&e)&&
     e.getFecha().comparar(desde)>=0&&
     e.getFecha().comparar(hasta)<=0){
   total++;
   if(e.getEstado()==1)exitos++;
  }
 }
 cout<<"Intentos: "<<total
     <<"; exitosas: "<<exitos
     <<"; no realizadas: "<<total-exitos
     <<"; exito: "<<fixed<<setprecision(2)
     <<(total==0?0.0:100.0*exitos/total)<<"%\n";
}

void informeRecibida(){
 Fecha desde=pedirFecha("Desde"),hasta=pedirFecha("Hasta");
 Cliente c;
 Recepcion r;
 DetalleRecepcion d;
 int general=0;
 for(int i=0;i<archivoCliente.cantidad();i++){
  if(archivoCliente.leer(i,&c)&&!c.getEliminado()){
   int cant=0;
   for(int j=0;j<archivoRecepcion.cantidad();j++){
    if(archivoRecepcion.leer(j,&r)&&!r.getEliminado()&&
       r.getEstado()==1&&r.getIdCliente()==c.getIdCliente()&&
       r.getFecha().comparar(desde)>=0&&
       r.getFecha().comparar(hasta)<=0){
     for(int k=0;k<archivoDetalleRecepcion.cantidad();k++){
      if(archivoDetalleRecepcion.leer(k,&d)&&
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

void informeUbicaciones(){
 Fecha desde=pedirFecha("Desde"),hasta=pedirFecha("Hasta");
 if(desde.comparar(hasta)>0){
  cout<<"Rango de fechas incorrecto.\n";
  return;
 }
 int n=archivoProducto.cantidad();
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
  if(!archivoProducto.leer(i,&pr)||pr.getEliminado())continue;
  bool yaExiste=false;
  for(int j=0;j<grupos;j++)
   if(productos[j].getIdSucursal()==pr.getIdSucursal()&&
      strcmp(productos[j].getUbicacion(),pr.getUbicacion())==0)
    yaExiste=true;
  if(!yaExiste)productos[grupos++]=pr;
 }
 for(int i=0;i<archivoDetallePicking.cantidad();i++){
  DetallePicking dp;
  Picking pi;
  Producto pr;
  int pos;
  if(!archivoDetallePicking.leer(i,&dp))continue;
  if(!archivoPicking.buscarPorId(dp.getIdPicking(),pos,&pi)||
     pi.getEstado()!=1||
     pi.getFechaFin().comparar(desde)<0||
     pi.getFechaFin().comparar(hasta)>0)continue;
  if(!archivoProducto.buscarPorId(dp.getIdProducto(),pos,&pr)||
     pr.getEliminado())continue;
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

// ---------------- RESPALDO Y EXPORTACION ----------------

Archivo *archivos[14]={
 &archivoCliente,&archivoSucursal,&archivoProducto,
 &archivoRecepcion,&archivoDetalleRecepcion,
 &archivoPedido,&archivoDetallePedido,
 &archivoPicking,&archivoDetallePicking,
 &archivoPaquete,&archivoDetallePaquete,
 &archivoChofer,&archivoVehiculo,&archivoEntrega
};

bool copiarArchivo(const char *origen,const char *destino){
 FILE *entrada=fopen(origen,"rb");
 if(entrada==nullptr)return false;
 FILE *salida=fopen(destino,"wb");
 if(salida==nullptr){
  fclose(entrada);return false;
 }
 char bloque[4096];
 size_t leidos;
 bool ok=true;
 while((leidos=fread(bloque,1,sizeof(bloque),entrada))>0){
  if(fwrite(bloque,1,leidos,salida)!=leidos){
   ok=false;break;
  }
 }
 if(ferror(entrada))ok=false;
 if(fclose(salida)!=0)ok=false;
 fclose(entrada);
 return ok;
}
void respaldo(bool restaurar){
 cout<<"1 a 14: archivo individual; 15: todos\n";
 int num=pedirEntero("Seleccion: ");
 if(num<1||num>15)return;
 if(restaurar){
  int codigo=pedirEntero("Para confirmar restauracion ingrese 47839: ");
  if(codigo!=47839)return;
 }
 for(int i=0;i<14;i++){
  if(num==15||num==i+1){
   char copia[120];
   snprintf(copia,sizeof(copia),"%s.bkp",archivos[i]->getNombre());
   bool ok=restaurar?
    copiarArchivo(copia,archivos[i]->getNombre()):
    copiarArchivo(archivos[i]->getNombre(),copia);
   cout<<archivos[i]->getNombre()<<": "<<(ok?"OK":"ERROR")<<"\n";
  }
 }
}

//Fragmento 7: exportación CSV

void csvTexto(FILE *f,const char *s){
 fputc('"',f);
 for(const char *p=s;*p;p++){
  if(*p=='"')fputc('"',f);
  fputc(*p,f);
 }
 fputc('"',f);
}
void csvFecha(FILE *f,const Fecha &d){
 fprintf(f,"%02d/%02d/%04d",d.getDia(),d.getMes(),d.getAnio());
}
void csvCliente(FILE *f,const Cliente &r){
 fprintf(f,"%d,",r.getIdCliente());
 csvTexto(f,r.getRazonSocial());fputc(',',f);
 csvTexto(f,r.getCuit());fputc(',',f);
 csvTexto(f,r.getTelefono());fputc(',',f);
 csvTexto(f,r.getEmail());fputc(',',f);
 csvTexto(f,r.getDomicilio());
 fprintf(f,",%d\n",(int)r.getEliminado());
}
void csvSucursal(FILE *f,const Sucursal &r){
 fprintf(f,"%d,",r.getIdSucursal());
 csvTexto(f,r.getNombre());fputc(',',f);
 csvTexto(f,r.getDireccion());fputc(',',f);
 csvTexto(f,r.getLocalidad());fputc(',',f);
 csvTexto(f,r.getProvincia());
 fprintf(f,",%d\n",(int)r.getEliminado());
}
void csvProducto(FILE *f,const Producto &r){
 fprintf(f,"%d,%d,%d,",r.getIdProducto(),r.getIdCliente(),r.getIdSucursal());
 csvTexto(f,r.getSku());fputc(',',f);
 csvTexto(f,r.getDescripcion());
 fprintf(f,",%d,",r.getStock());
 csvTexto(f,r.getUbicacion());
 fprintf(f,",%d,%d\n",r.getStockBloqueado(),(int)r.getEliminado());
}
void csvRecepcion(FILE *f,const Recepcion &r){
 fprintf(f,"%d,%d,%d,",r.getIdRecepcion(),r.getIdCliente(),r.getIdSucursal());
 csvFecha(f,r.getFecha());
 fprintf(f,",%d,%d\n",r.getEstado(),(int)r.getEliminado());
}
void csvDetalleRecepcion(FILE *f,const DetalleRecepcion &r){
 fprintf(f,"%d,%d,%d\n",r.getIdRecepcion(),r.getIdProducto(),r.getCantidad());
}
void csvPedido(FILE *f,const Pedido &r){
 fprintf(f,"%d,%d,%d,",r.getIdPedido(),r.getIdCliente(),r.getIdSucursal());
 csvFecha(f,r.getFecha());fputc(',',f);
 csvTexto(f,r.getNombreDestinatario());fputc(',',f);
 csvTexto(f,r.getDireccionDestinatario());fputc(',',f);
 csvTexto(f,r.getTelefonoDestinatario());
 fprintf(f,",%d,%d\n",r.getEstado(),(int)r.getEliminado());
}
void csvDetallePedido(FILE *f,const DetallePedido &r){
 fprintf(f,"%d,%d,%d\n",r.getIdPedido(),r.getIdProducto(),r.getCantidad());
}
void csvPicking(FILE *f,const Picking &r){
 fprintf(f,"%d,%d,",r.getIdPicking(),r.getIdPedido());
 csvFecha(f,r.getFechaInicio());fputc(',',f);
 csvFecha(f,r.getFechaFin());
 fprintf(f,",%d\n",r.getEstado());
}
void csvDetallePicking(FILE *f,const DetallePicking &r){
 fprintf(f,"%d,%d,%d\n",r.getIdPicking(),r.getIdProducto(),r.getCantidad());
}
void csvPaquete(FILE *f,const Paquete &r){
 fprintf(f,"%d,%d,%d,%.2f,%d,%d\n",
  r.getIdPaquete(),r.getIdPedido(),r.getNumeroBulto(),
  (double)r.getPeso(),r.getEstado(),(int)r.getEliminado());
}
void csvDetallePaquete(FILE *f,const DetallePaquete &r){
 fprintf(f,"%d,%d,%d\n",r.getIdPaquete(),r.getIdProducto(),r.getCantidad());
}
void csvChofer(FILE *f,const Chofer &r){
 fprintf(f,"%d,%d,",r.getIdChofer(),r.getDni());
 csvTexto(f,r.getNombre());fputc(',',f);
 csvTexto(f,r.getApellido());fputc(',',f);
 csvTexto(f,r.getTelefono());
 fprintf(f,",%d\n",(int)r.getEliminado());
}
void csvVehiculo(FILE *f,const Vehiculo &r){
 fprintf(f,"%d,",r.getIdVehiculo());
 csvTexto(f,r.getPatente());fputc(',',f);
 csvTexto(f,r.getMarca());fputc(',',f);
 csvTexto(f,r.getModelo());
 fprintf(f,",%.2f,%d,%d\n",
  (double)r.getCapacidadCarga(),
  (int)r.getDisponible(),(int)r.getEliminado());
}
void csvEntrega(FILE *f,const Entrega &r){
 fprintf(f,"%d,%d,%d,%d,",
  r.getIdEntrega(),r.getIdPaquete(),r.getIdChofer(),r.getIdVehiculo());
 csvFecha(f,r.getFecha());
 fprintf(f,",%d,",r.getEstado());
 csvTexto(f,r.getMotivo());
 fputc('\n',f);
}

void exportarCsv(){
 cout<<"1 a 14: archivo individual; 15: todos\n";
 int n=pedirEntero("Seleccion: ");
 if(n<1||n>15)return;
 for(int j=0;j<14;j++){
  if(n!=15&&n!=j+1)continue;
  char nombre[120];
  snprintf(nombre,sizeof(nombre),"%s.csv",archivos[j]->getNombre());
  FILE *f=fopen(nombre,"w");
  if(f==nullptr){
   cout<<"No se pudo abrir "<<nombre<<"\n";continue;
  }
  switch(j){
   case 0:{
    fprintf(f,"idCliente,razonSocial,cuit,telefono,email,domicilio,eliminado\n");
    Cliente r;
    for(int i=0;i<archivoCliente.cantidad();i++)
     if(archivoCliente.leer(i,&r))csvCliente(f,r);
    break;
   }
   case 1:{
    fprintf(f,"idSucursal,nombre,direccion,localidad,provincia,eliminado\n");
    Sucursal r;
    for(int i=0;i<archivoSucursal.cantidad();i++)
     if(archivoSucursal.leer(i,&r))csvSucursal(f,r);
    break;
   }
   case 2:{
    fprintf(f,"idProducto,idCliente,idSucursal,sku,descripcion,stock,ubicacion,stockBloqueado,eliminado\n");
    Producto r;
    for(int i=0;i<archivoProducto.cantidad();i++)
     if(archivoProducto.leer(i,&r))csvProducto(f,r);
    break;
   }
   case 3:{
    fprintf(f,"idRecepcion,idCliente,idSucursal,fecha,estado,eliminado\n");
    Recepcion r;
    for(int i=0;i<archivoRecepcion.cantidad();i++)
     if(archivoRecepcion.leer(i,&r))csvRecepcion(f,r);
    break;
   }
   case 4:{
    fprintf(f,"idRecepcion,idProducto,cantidad\n");
    DetalleRecepcion r;
    for(int i=0;i<archivoDetalleRecepcion.cantidad();i++)
     if(archivoDetalleRecepcion.leer(i,&r))csvDetalleRecepcion(f,r);
    break;
   }
   case 5:{
    fprintf(f,"idPedido,idCliente,idSucursal,fecha,nombreDestinatario,direccionDestinatario,telefonoDestinatario,estado,eliminado\n");
    Pedido r;
    for(int i=0;i<archivoPedido.cantidad();i++)
     if(archivoPedido.leer(i,&r))csvPedido(f,r);
    break;
   }
   case 6:{
    fprintf(f,"idPedido,idProducto,cantidad\n");
    DetallePedido r;
    for(int i=0;i<archivoDetallePedido.cantidad();i++)
     if(archivoDetallePedido.leer(i,&r))csvDetallePedido(f,r);
    break;
   }
   case 7:{
    fprintf(f,"idPicking,idPedido,fechaInicio,fechaFin,estado\n");
    Picking r;
    for(int i=0;i<archivoPicking.cantidad();i++)
     if(archivoPicking.leer(i,&r))csvPicking(f,r);
    break;
   }
   case 8:{
    fprintf(f,"idPicking,idProducto,cantidad\n");
    DetallePicking r;
    for(int i=0;i<archivoDetallePicking.cantidad();i++)
     if(archivoDetallePicking.leer(i,&r))csvDetallePicking(f,r);
    break;
   }
   case 9:{
    fprintf(f,"idPaquete,idPedido,numeroBulto,peso,estado,eliminado\n");
    Paquete r;
    for(int i=0;i<archivoPaquete.cantidad();i++)
     if(archivoPaquete.leer(i,&r))csvPaquete(f,r);
    break;
   }
   case 10:{
    fprintf(f,"idPaquete,idProducto,cantidad\n");
    DetallePaquete r;
    for(int i=0;i<archivoDetallePaquete.cantidad();i++)
     if(archivoDetallePaquete.leer(i,&r))csvDetallePaquete(f,r);
    break;
   }
   case 11:{
    fprintf(f,"idChofer,dni,nombre,apellido,telefono,eliminado\n");
    Chofer r;
    for(int i=0;i<archivoChofer.cantidad();i++)
     if(archivoChofer.leer(i,&r))csvChofer(f,r);
    break;
   }
   case 12:{
    fprintf(f,"idVehiculo,patente,marca,modelo,capacidadCarga,disponible,eliminado\n");
    Vehiculo r;
    for(int i=0;i<archivoVehiculo.cantidad();i++)
     if(archivoVehiculo.leer(i,&r))csvVehiculo(f,r);
    break;
   }
   case 13:{
    fprintf(f,"idEntrega,idPaquete,idChofer,idVehiculo,fecha,estado,motivo\n");
    Entrega r;
    for(int i=0;i<archivoEntrega.cantidad();i++)
     if(archivoEntrega.leer(i,&r))csvEntrega(f,r);
    break;
   }
  }
  fclose(f);
  cout<<"Exportado "<<nombre<<"\n";
 }
}

//Fragmento 8: consultas y menú principal

void consultaProductosAvanzada(){
 int op=pedirEntero("Producto: 1-SKU / 2-Descripcion / 3-Estado de stock: ");
 if(op<1||op>3)return;
 char texto[80]={};
 int estado=-1;
 if(op==1)pedirTexto("SKU: ",texto,80);
 if(op==2)pedirTexto("Descripcion (contiene): ",texto,80);
 if(op==3)estado=pedirEntero("Estado 1-Disponible / 2-Sin stock / 3-Bloqueado: ");
 int hallados=0;
 Producto p;
 for(int i=0;i<archivoProducto.cantidad();i++){
  if(!archivoProducto.leer(i,&p)||p.getEliminado())continue;
  bool cumple=false;
  if(op==1)cumple=strcmp(p.getSku(),texto)==0;
  else if(op==2)cumple=strstr(p.getDescripcion(),texto)!=nullptr;
  else{
   if(estado==1)cumple=p.getStockDisponible()>0;
   if(estado==2)cumple=p.getStock()==0;
   if(estado==3)cumple=p.getStock()>0&&p.getStockDisponible()==0;
  }
  if(cumple){
   mostrarProducto(p);
   hallados++;
  }
 }
 if(!hallados)cout<<"No se encontraron productos.\n";
}

void consultaStock(){
 int op=pedirEntero("Stock: 1-Por SKU / 2-Por situacion: ");
 char sku[40]={};
 int estado=0;
 if(op==1)pedirTexto("SKU: ",sku,40);
 else if(op==2)
  estado=pedirEntero("Situacion 1-Disponible,2-Sin stock,3-Bloqueado: ");
 else return;
 int hallados=0;
 Producto p;
 for(int i=0;i<archivoProducto.cantidad();i++){
  if(!archivoProducto.leer(i,&p)||p.getEliminado())continue;
  bool coincide=op==1?
   strcmp(p.getSku(),sku)==0:
   (estado==1?p.getStockDisponible()>0:
   (estado==2?p.getStock()==0:
   (estado==3?p.getStock()>0&&p.getStockDisponible()==0:false)));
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

void consultaPedidosAvanzada(){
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
 for(int i=0;i<archivoPedido.cantidad();i++){
  if(!archivoPedido.leer(i,&p)||p.getEliminado())continue;
  bool coincide=op==1?p.getIdPedido()==numero:
   op==2?p.getIdCliente()==numero:
   op==3?p.getFecha().comparar(desde)>=0&&
      p.getFecha().comparar(hasta)<=0:
      p.getEstado()==estado;
  if(coincide){
   mostrarPedido(p);
   hallados++;
  }
 }
 if(!hallados)cout<<"No se encontraron pedidos.\n";
}

void consultaRecepcionesAvanzada(){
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
 for(int i=0;i<archivoRecepcion.cantidad();i++){
  if(!archivoRecepcion.leer(i,&r)||r.getEliminado())continue;
  bool coincide=op==1?r.getIdRecepcion()==numero:
   op==2?(r.getFecha().comparar(desde)>=0&&
          r.getFecha().comparar(hasta)<=0):
         r.getEstado()==numero;
  if(coincide){
   mostrarRecepcion(r);
   hallados++;
  }
 }
 if(!hallados)cout<<"No se encontraron recepciones.\n";
}

void menuConsultas(){
 int op;
 do{
  cout<<"\nCONSULTAS\n";
  cout<<"1 Producto (SKU, descripcion o estado)\n";
  cout<<"2 Stock\n";
  cout<<"3 Pedidos (numero, cliente, fechas o estado)\n";
  cout<<"4 Recepciones (numero, fechas o estado)\n";
  cout<<"0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:consultaProductosAvanzada();break;
   case 2:consultaStock();break;
   case 3:consultaPedidosAvanzada();break;
   case 4:consultaRecepcionesAvanzada();break;
  }
 }while(op!=0);
}

void menuConfiguracion(){
 int op;
 do{
  cout<<"\nCONFIGURACION\n";
  cout<<"1 Backup\n2 Restaurar\n3 Exportar CSV\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:respaldo(false);break;
   case 2:respaldo(true);break;
   case 3:exportarCsv();break;
  }
 }while(op!=0);
}

void menuInformes(){
 int op;
 do{
  cout<<"\nINFORMES\n";
  cout<<"1 Pedidos por mes\n";
  cout<<"2 Pedidos por cliente\n";
  cout<<"3 Productos con mayor salida\n";
  cout<<"4 Inventario\n";
  cout<<"5 Stock por cliente\n";
  cout<<"6 Entregas por chofer\n";
  cout<<"7 Efectividad\n";
  cout<<"8 Mercaderia recibida\n";
  cout<<"9 Picking por ubicacion\n";
  cout<<"0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:informePedidosMes();break;
   case 2:informePedidosCliente();break;
   case 3:informeProductosSalida();break;
   case 4:informeInventario();break;
   case 5:informeStockCliente();break;
   case 6:informeChoferes();break;
   case 7:informeEfectividad();break;
   case 8:informeRecibida();break;
   case 9:informeUbicaciones();break;
  }
 }while(op!=0);
}

void menuArchivos(){
 int op;
 do{
  cout<<"\nARCHIVOS / MAESTROS (1-14)\n";
  cout<<"1 Cliente\n";
  cout<<"2 Sucursal\n";
  cout<<"3 Producto\n";
  cout<<"4 Recepcion\n";
  cout<<"5 DetalleRecepcion\n";
  cout<<"6 Pedido\n";
  cout<<"7 DetallePedido\n";
  cout<<"8 Picking\n";
  cout<<"9 DetallePicking\n";
  cout<<"10 Paquete\n";
  cout<<"11 DetallePaquete\n";
  cout<<"12 Chofer\n";
  cout<<"13 Vehiculo\n";
  cout<<"14 Entrega\n";
  cout<<"0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:menuCliente();break;
   case 2:menuSucursal();break;
   case 3:menuProducto();break;
   case 4:menuRecepcion();break;
   case 5:menuDetalleRecepcion();break;
   case 6:menuPedido();break;
   case 7:menuDetallePedido();break;
   case 8:menuPicking();break;
   case 9:menuDetallePicking();break;
   case 10:menuPaquete();break;
   case 11:menuDetallePaquete();break;
   case 12:menuChofer();break;
   case 13:menuVehiculo();break;
   case 14:menuEntrega();break;
  }
 }while(op!=0);
}

void menuOperaciones(){
 int op;
 do{
  cout<<"\nOPERACIONES\n";
  cout<<"1 Agregar detalle de recepcion\n";
  cout<<"2 Confirmar recepcion (suma stock)\n";
  cout<<"3 Agregar detalle de pedido\n";
  cout<<"4 Preparar detalles de picking\n";
  cout<<"5 Confirmar picking (descuenta stock)\n";
  cout<<"6 Agregar detalle a paquete\n";
  cout<<"7 Confirmar packing\n";
  cout<<"8 Registrar intento de entrega\n";
  cout<<"9 Bloquear / liberar stock\n";
  cout<<"0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:cargarDetalleRecepcion();break;
   case 2:confirmarRecepcion();break;
   case 3:cargarDetallePedido();break;
   case 4:comenzarPicking();break;
   case 5:confirmarPicking();break;
   case 6:cargarDetallePaquete();break;
   case 7:confirmarPacking();break;
   case 8:registrarEntrega();break;
   case 9:administrarStockBloqueado();break;
  }
 }while(op!=0);
}

int main(){
 int op;
 do{
  cout<<"\n=========================================\n";
  cout<<"SISTEMA DE GESTION LOGISTICA - GRUPO 7\n";
  cout<<"1 Archivos y entidades\n";
  cout<<"2 Operaciones logisticas\n";
  cout<<"3 Informes\n";
  cout<<"4 Configuracion\n";
  cout<<"5 Consultas\n";
  cout<<"0 Salir\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:menuArchivos();break;
   case 2:menuOperaciones();break;
   case 3:menuInformes();break;
   case 4:menuConfiguracion();break;
   case 5:menuConsultas();break;
  }
 }while(op!=0);
 return 0;
}

