#ifndef PRODUCTOMANAGER_H
#define PRODUCTOMANAGER_H
#include "ProductoArchivo.h"

class ProductoManager {
private:
 ProductoArchivo _archivo;
 void mostrar(const Producto &r);
 void cargarCampos(Producto &r, bool modificar);
public:
 void cargar();
 void listar();
 void consultar();
 void baja();
 bool existe(int id);
 void administrarStockBloqueado();
};
#endif
