#ifndef CONFIGURACIONMANAGER_H
#define CONFIGURACIONMANAGER_H
#include <cstdio>
#include "ClienteArchivo.h"
#include "SucursalArchivo.h"
#include "ProductoArchivo.h"
#include "RecepcionArchivo.h"
#include "DetalleRecepcionArchivo.h"
#include "PedidoArchivo.h"
#include "DetallePedidoArchivo.h"
#include "PickingArchivo.h"
#include "DetallePickingArchivo.h"
#include "PaqueteArchivo.h"
#include "DetallePaqueteArchivo.h"
#include "ChoferArchivo.h"
#include "VehiculoArchivo.h"
#include "EntregaArchivo.h"

class ConfiguracionManager {
private:
 ClienteArchivo _archivoCliente;
 SucursalArchivo _archivoSucursal;
 ProductoArchivo _archivoProducto;
 RecepcionArchivo _archivoRecepcion;
 DetalleRecepcionArchivo _archivoDetalleRecepcion;
 PedidoArchivo _archivoPedido;
 DetallePedidoArchivo _archivoDetallePedido;
 PickingArchivo _archivoPicking;
 DetallePickingArchivo _archivoDetallePicking;
 PaqueteArchivo _archivoPaquete;
 DetallePaqueteArchivo _archivoDetallePaquete;
 ChoferArchivo _archivoChofer;
 VehiculoArchivo _archivoVehiculo;
 EntregaArchivo _archivoEntrega;
 const char *nombreArchivo(int indice) const;
 bool copiarArchivo(const char *origen, const char *destino);
 void copiar(bool restaurar);
 void csvTexto(FILE *f, const char *s);
 void csvFecha(FILE *f, const Fecha &d);
 void csv(FILE *f, const Cliente &r);
 void csv(FILE *f, const Sucursal &r);
 void csv(FILE *f, const Producto &r);
 void csv(FILE *f, const Recepcion &r);
 void csv(FILE *f, const DetalleRecepcion &r);
 void csv(FILE *f, const Pedido &r);
 void csv(FILE *f, const DetallePedido &r);
 void csv(FILE *f, const Picking &r);
 void csv(FILE *f, const DetallePicking &r);
 void csv(FILE *f, const Paquete &r);
 void csv(FILE *f, const DetallePaquete &r);
 void csv(FILE *f, const Chofer &r);
 void csv(FILE *f, const Vehiculo &r);
 void csv(FILE *f, const Entrega &r);
public:
 void respaldar();
 void restaurar();
 void exportarCsv();
};
#endif
