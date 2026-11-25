#ifndef PEDIDOMANAGER_H
#define PEDIDOMANAGER_H
#include "PedidoArchivo.h"
#include "DetallePedidoArchivo.h"

class PedidoManager {
private:
 PedidoArchivo _archivo;
 DetallePedidoArchivo _archivoDetalle;
 void mostrar(const Pedido &r);
 void cargarCampos(Pedido &r, bool modificar);
 void mostrarDetalle(const DetallePedido &r);
public:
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
