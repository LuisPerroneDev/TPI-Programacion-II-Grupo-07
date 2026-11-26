#ifndef PICKINGMANAGER_H
#define PICKINGMANAGER_H
#include "PickingArchivo.h"
#include "DetallePickingArchivo.h"
#include "PedidoArchivo.h"
#include "DetallePedidoArchivo.h"
#include "ProductoArchivo.h"

class PickingManager {
private:
 PickingArchivo _archivo;
 DetallePickingArchivo _archivoDetalle;
 PedidoArchivo _archivoPedido;
 DetallePedidoArchivo _archivoDetallePedido;
 ProductoArchivo _archivoProducto;
 void cargarCampos(Picking &r, bool modificar);
 void mostrarDetalle(const DetallePicking &r);
public:
 void mostrar(const Picking &r);
 void cargar();
 void listar();
 void consultar();
 bool existe(int id);
 void listarDetalle();
 void consultarDetalle();
 void comenzar();
 void confirmar();
};
#endif
