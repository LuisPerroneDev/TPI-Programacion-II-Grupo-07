#include <iostream>
#include "Menu.h"
#include "Utilidades.h"

using namespace std;

void Menu::principal() {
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
}

void Menu::menuArchivos() {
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

void Menu::menuOperaciones() {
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
   case 1:_recepciones.cargarDetalle();break;
   case 2:_recepciones.confirmar();break;
   case 3:_pedidos.cargarDetalle();break;
   case 4:_picking.comenzar();break;
   case 5:_picking.confirmar();break;
   case 6:_paquetes.cargarDetalle();break;
   case 7:_paquetes.confirmarPacking();break;
   case 8:_entregas.registrar();break;
   case 9:_productos.administrarStockBloqueado();break;
  }
 }while(op!=0);
}

void Menu::menuInformes() {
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
   case 1:_informes.pedidosMes();break;
   case 2:_informes.pedidosCliente();break;
   case 3:_informes.productosSalida();break;
   case 4:_informes.inventario();break;
   case 5:_informes.stockCliente();break;
   case 6:_informes.choferes();break;
   case 7:_informes.efectividad();break;
   case 8:_informes.recibida();break;
   case 9:_informes.ubicaciones();break;
  }
 }while(op!=0);
}

void Menu::menuConfiguracion() {
 int op;
 do{
  cout<<"\nCONFIGURACION\n";
  cout<<"1 Backup\n2 Restaurar\n3 Exportar CSV\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_configuracion.respaldar();break;
   case 2:_configuracion.restaurar();break;
   case 3:_configuracion.exportarCsv();break;
  }
 }while(op!=0);
}

void Menu::menuConsultas() {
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
   case 1:_consultas.productosAvanzada();break;
   case 2:_consultas.stock();break;
   case 3:_consultas.pedidosAvanzada();break;
   case 4:_consultas.recepcionesAvanzada();break;
  }
 }while(op!=0);
}

void Menu::menuCliente() {
 int op;
 do{
  cout<<"\n--- CLIENTE ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_clientes.cargar();break;
   case 2:_clientes.listar();break;
   case 3:_clientes.consultar();break;
   case 4:_clientes.baja();break;
  }
 }while(op!=0);
}

void Menu::menuSucursal() {
 int op;
 do{
  cout<<"\n--- SUCURSAL ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_sucursales.cargar();break;
   case 2:_sucursales.listar();break;
   case 3:_sucursales.consultar();break;
   case 4:_sucursales.baja();break;
  }
 }while(op!=0);
}

void Menu::menuProducto() {
 int op;
 do{
  cout<<"\n--- PRODUCTO ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_productos.cargar();break;
   case 2:_productos.listar();break;
   case 3:_productos.consultar();break;
   case 4:_productos.baja();break;
  }
 }while(op!=0);
}

void Menu::menuRecepcion() {
 int op;
 do{
  cout<<"\n--- RECEPCION ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_recepciones.cargar();break;
   case 2:_recepciones.listar();break;
   case 3:_recepciones.consultar();break;
   case 4:_recepciones.baja();break;
  }
 }while(op!=0);
}

void Menu::menuDetalleRecepcion() {
 int op;
 do{
  cout<<"\n--- DETALLE RECEPCION ---\n";
  cout<<"Los detalles se cargan desde Operaciones logisticas.\n";
  cout<<"1 Listar todos\n2 Consultar por recepcion\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_recepciones.listarDetalle();break;
   case 2:_recepciones.consultarDetalle();break;
  }
 }while(op!=0);
}

void Menu::menuPedido() {
 int op;
 do{
  cout<<"\n--- PEDIDO ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_pedidos.cargar();break;
   case 2:_pedidos.listar();break;
   case 3:_pedidos.consultar();break;
   case 4:_pedidos.baja();break;
  }
 }while(op!=0);
}

void Menu::menuDetallePedido() {
 int op;
 do{
  cout<<"\n--- DETALLE PEDIDO ---\n";
  cout<<"Los detalles se cargan desde Operaciones logisticas.\n";
  cout<<"1 Listar todos\n2 Consultar por pedido\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_pedidos.listarDetalle();break;
   case 2:_pedidos.consultarDetalle();break;
  }
 }while(op!=0);
}

void Menu::menuPicking() {
 int op;
 do{
  cout<<"\n--- PICKING ---\n1 Alta\n2 Listar\n3 Consultar\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_picking.cargar();break;
   case 2:_picking.listar();break;
   case 3:_picking.consultar();break;
  }
 }while(op!=0);
}

void Menu::menuDetallePicking() {
 int op;
 do{
  cout<<"\n--- DETALLE PICKING ---\n";
  cout<<"Los detalles se generan desde Operaciones logisticas.\n";
  cout<<"1 Listar todos\n2 Consultar por picking\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_picking.listarDetalle();break;
   case 2:_picking.consultarDetalle();break;
  }
 }while(op!=0);
}

void Menu::menuPaquete() {
 int op;
 do{
  cout<<"\n--- PAQUETE ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_paquetes.cargar();break;
   case 2:_paquetes.listar();break;
   case 3:_paquetes.consultar();break;
   case 4:_paquetes.baja();break;
  }
 }while(op!=0);
}

void Menu::menuDetallePaquete() {
 int op;
 do{
  cout<<"\n--- DETALLE PAQUETE ---\n";
  cout<<"Los detalles se cargan desde Operaciones logisticas.\n";
  cout<<"1 Listar todos\n2 Consultar por paquete\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_paquetes.listarDetalle();break;
   case 2:_paquetes.consultarDetalle();break;
  }
 }while(op!=0);
}

void Menu::menuChofer() {
 int op;
 do{
  cout<<"\n--- CHOFER ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_choferes.cargar();break;
   case 2:_choferes.listar();break;
   case 3:_choferes.consultar();break;
   case 4:_choferes.baja();break;
  }
 }while(op!=0);
}

void Menu::menuVehiculo() {
 int op;
 do{
  cout<<"\n--- VEHICULO ---\n1 Alta\n2 Listar\n3 Consultar\n4 Baja logica\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_vehiculos.cargar();break;
   case 2:_vehiculos.listar();break;
   case 3:_vehiculos.consultar();break;
   case 4:_vehiculos.baja();break;
  }
 }while(op!=0);
}

void Menu::menuEntrega() {
 int op;
 do{
  cout<<"\n--- ENTREGA ---\n1 Alta\n2 Listar\n3 Consultar\n0 Volver\n";
  op=pedirEntero("Opcion: ");
  switch(op){
   case 1:_entregas.cargar();break;
   case 2:_entregas.listar();break;
   case 3:_entregas.consultar();break;
  }
 }while(op!=0);
}
