#ifndef PRODUCTOARCHIVO_H
#define PRODUCTOARCHIVO_H
#include "Archivo.h"
#include "Producto.h"

class ProductoArchivo {
private:
 Archivo _archivo;
public:
 ProductoArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, Producto &reg) const;
 bool guardar(const Producto &reg) const;
 bool modificar(int pos, const Producto &reg) const;
 int buscarPorId(int id) const;
};
#endif
