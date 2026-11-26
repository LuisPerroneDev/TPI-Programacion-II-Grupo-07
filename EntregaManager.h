#ifndef ENTREGAMANAGER_H
#define ENTREGAMANAGER_H
#include "EntregaArchivo.h"
#include "PaqueteArchivo.h"
#include "PedidoArchivo.h"
#include "ChoferArchivo.h"
#include "VehiculoArchivo.h"

class EntregaManager {
private:
 EntregaArchivo _archivo;
 PaqueteArchivo _archivoPaquete;
 PedidoArchivo _archivoPedido;
 ChoferArchivo _archivoChofer;
 VehiculoArchivo _archivoVehiculo;
public:
 void mostrar(const Entrega &r);
 void cargar();
 void listar();
 void consultar();
 bool existe(int id);
 void registrar();
};
#endif
