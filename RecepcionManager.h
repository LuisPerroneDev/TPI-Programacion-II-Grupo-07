#ifndef RECEPCIONMANAGER_H
#define RECEPCIONMANAGER_H
#include "RecepcionArchivo.h"
#include "DetalleRecepcionArchivo.h"
#include "ClienteArchivo.h"
#include "SucursalArchivo.h"
#include "ProductoArchivo.h"

class RecepcionManager {
private:
 RecepcionArchivo _archivo;
 DetalleRecepcionArchivo _archivoDetalle;
 ClienteArchivo _archivoCliente;
 SucursalArchivo _archivoSucursal;
 ProductoArchivo _archivoProducto;
 void cargarCampos(Recepcion &r, bool modificar);
 void mostrarDetalle(const DetalleRecepcion &r);
public:
 void mostrar(const Recepcion &r);
 void cargar();
 void listar();
 void consultar();
 void baja();
 bool existe(int id);
 void cargarDetalle();
 void listarDetalle();
 void consultarDetalle();
 void confirmar();
};
#endif
