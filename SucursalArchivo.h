#ifndef SUCURSALARCHIVO_H
#define SUCURSALARCHIVO_H
#include "Archivo.h"
#include "Sucursal.h"

class SucursalArchivo {
private:
 Archivo _archivo;
public:
 SucursalArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, Sucursal &reg) const;
 bool guardar(const Sucursal &reg) const;
 bool modificar(int pos, const Sucursal &reg) const;
 int buscarPorId(int id) const;
};
#endif
