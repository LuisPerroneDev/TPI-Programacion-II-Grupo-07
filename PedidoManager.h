#ifndef PEDIDOMANAGER_H
#define PEDIDOMANAGER_H
#include "PedidoArchivo.h"
#include "DetallePedidoArchivo.h"
#include "ClienteArchivo.h"
#include "SucursalArchivo.h"
#include "ProductoArchivo.h"

class PedidoManager {
private:
 PedidoArchivo _archivo;
 DetallePedidoArchivo _archivoDetalle;
 ClienteArchivo _archivoCliente;
 SucursalArchivo _archivoSucursal;
 ProductoArchivo _archivoProducto;
 void cargarCampos(Pedido &r, bool modificar);
 void mostrarDetalle(const DetallePedido &r);
public:
 void mostrar(const Pedido &r);
 void cargar();
 void listar();
 void consultar();
 void baja();
 bool existe(int id);
 void cargarDetalle();
 void listarDetalle();
 void consultarDetalle();
};
#endif
