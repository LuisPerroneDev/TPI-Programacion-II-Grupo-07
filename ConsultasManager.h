#ifndef CONSULTASMANAGER_H
#define CONSULTASMANAGER_H
#include "ProductoArchivo.h"
#include "PedidoArchivo.h"
#include "RecepcionArchivo.h"
#include "ProductoManager.h"
#include "PedidoManager.h"
#include "RecepcionManager.h"

class ConsultasManager {
private:
 ProductoArchivo _archivoProducto;
 PedidoArchivo _archivoPedido;
 RecepcionArchivo _archivoRecepcion;
 ProductoManager _productos;
 PedidoManager _pedidos;
 RecepcionManager _recepciones;
public:
 void productosAvanzada();
 void stock();
 void pedidosAvanzada();
 void recepcionesAvanzada();
};
#endif
