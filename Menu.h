#ifndef MENU_H
#define MENU_H
#include "ClienteManager.h"
#include "SucursalManager.h"
#include "ProductoManager.h"
#include "RecepcionManager.h"
#include "PedidoManager.h"
#include "PickingManager.h"
#include "PaqueteManager.h"
#include "ChoferManager.h"
#include "VehiculoManager.h"
#include "EntregaManager.h"
#include "InformesManager.h"
#include "ConsultasManager.h"
#include "ConfiguracionManager.h"

class Menu {
private:
 ClienteManager _clientes;
 SucursalManager _sucursales;
 ProductoManager _productos;
 RecepcionManager _recepciones;
 PedidoManager _pedidos;
 PickingManager _picking;
 PaqueteManager _paquetes;
 ChoferManager _choferes;
 VehiculoManager _vehiculos;
 EntregaManager _entregas;
 InformesManager _informes;
 ConsultasManager _consultas;
 ConfiguracionManager _configuracion;
 void menuArchivos();
 void menuOperaciones();
 void menuInformes();
 void menuConfiguracion();
 void menuConsultas();
 void menuCliente();
 void menuSucursal();
 void menuProducto();
 void menuRecepcion();
 void menuDetalleRecepcion();
 void menuPedido();
 void menuDetallePedido();
 void menuPicking();
 void menuDetallePicking();
 void menuPaquete();
 void menuDetallePaquete();
 void menuChofer();
 void menuVehiculo();
 void menuEntrega();
public:
 void principal();
};
#endif
