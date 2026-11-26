#ifndef PICKINGARCHIVO_H
#define PICKINGARCHIVO_H
#include "Archivo.h"
#include "Picking.h"

class PickingArchivo {
private:
 Archivo _archivo;
public:
 PickingArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, Picking &reg) const;
 bool guardar(const Picking &reg) const;
 bool modificar(int pos, const Picking &reg) const;
 int buscarPorId(int id) const;
};
#endif
