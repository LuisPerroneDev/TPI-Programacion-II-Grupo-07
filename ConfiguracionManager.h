#ifndef CONFIGURACIONMANAGER_H
#define CONFIGURACIONMANAGER_H
#include <cstdio>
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

class ConfiguracionManager {
private:
 bool copiarArchivo(const char *origen, const char *destino);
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
