#ifndef PAQUETEMANAGER_H
#define PAQUETEMANAGER_H
#include "PaqueteArchivo.h"
#include "DetallePaqueteArchivo.h"
#include "PedidoArchivo.h"
#include "DetallePedidoArchivo.h"
#include "PickingArchivo.h"
#include "DetallePickingArchivo.h"

class PaqueteManager {
private:
 PaqueteArchivo _archivo;
 DetallePaqueteArchivo _archivoDetalle;
 PedidoArchivo _archivoPedido;
 DetallePedidoArchivo _archivoDetallePedido;
 PickingArchivo _archivoPicking;
 DetallePickingArchivo _archivoDetallePicking;
 void cargarCampos(Paquete &r, bool modificar);
 void mostrarDetalle(const DetallePaquete &r);
public:
 void mostrar(const Paquete &r);
 void cargar();
 void listar();
 void consultar();
 void baja();
 bool existe(int id);
 void cargarDetalle();
 void listarDetalle();
 void consultarDetalle();
 void confirmarPacking();
};
#endif
