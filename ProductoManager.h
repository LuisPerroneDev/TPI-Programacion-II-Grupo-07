#ifndef PRODUCTOMANAGER_H
#define PRODUCTOMANAGER_H
#include "ProductoArchivo.h"
#include "ClienteArchivo.h"
#include "SucursalArchivo.h"

class ProductoManager {
private:
 ProductoArchivo _archivo;
 ClienteArchivo _archivoCliente;
 SucursalArchivo _archivoSucursal;
 void cargarCampos(Producto &r, bool modificar);
public:
 void mostrar(const Producto &r);
 void cargar();
 void listar();
 void consultar();
 void baja();
 bool existe(int id);
 void administrarStockBloqueado();
};
#endif
