#ifndef DETALLEPICKINGARCHIVO_H
#define DETALLEPICKINGARCHIVO_H
#include "Archivo.h"
#include "DetallePicking.h"

class DetallePickingArchivo {
private:
 Archivo _archivo;
public:
 DetallePickingArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, DetallePicking &reg) const;
 bool guardar(const DetallePicking &reg) const;
 bool modificar(int pos, const DetallePicking &reg) const;
};
#endif
