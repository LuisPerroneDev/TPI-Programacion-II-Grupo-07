#include "ProductoArchivo.h"

ProductoArchivo::ProductoArchivo() : _archivo("Productos.dat", sizeof(Producto)) {}
int ProductoArchivo::cantidad() const {return _archivo.cantidad();}
bool ProductoArchivo::leer(int pos, Producto &reg) const {return _archivo.leer(pos, &reg);}
bool ProductoArchivo::guardar(const Producto &reg) const {return _archivo.guardar(&reg);}
bool ProductoArchivo::modificar(int pos, const Producto &reg) const {return _archivo.modificar(pos, &reg);}
int ProductoArchivo::buscarPorId(int id) const {
 Producto reg;
 int pos;
 return _archivo.buscarPorId(id, pos, &reg) ? pos : -1;
}

const char *ProductoArchivo::getNombre() const {return _archivo.getNombre();}
