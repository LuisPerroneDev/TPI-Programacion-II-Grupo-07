#ifndef INFORMESMANAGER_H
#define INFORMESMANAGER_H
#include "ClienteArchivo.h"
#include "ProductoArchivo.h"
#include "RecepcionArchivo.h"
#include "DetalleRecepcionArchivo.h"
#include "PedidoArchivo.h"
#include "PickingArchivo.h"
#include "DetallePickingArchivo.h"
#include "ChoferArchivo.h"
#include "EntregaArchivo.h"

class InformesManager {
private:
 ClienteArchivo _archivoCliente;
 ProductoArchivo _archivoProducto;
 RecepcionArchivo _archivoRecepcion;
 DetalleRecepcionArchivo _archivoDetalleRecepcion;
 PedidoArchivo _archivoPedido;
 PickingArchivo _archivoPicking;
 DetallePickingArchivo _archivoDetallePicking;
 ChoferArchivo _archivoChofer;
 EntregaArchivo _archivoEntrega;
public:
 void pedidosMes();
 void pedidosCliente();
 void productosSalida();
 void inventario();
 void stockCliente();
 void choferes();
 void efectividad();
 void recibida();
 void ubicaciones();
};
#endif
