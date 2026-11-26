#ifndef VEHICULOARCHIVO_H
#define VEHICULOARCHIVO_H
#include "Archivo.h"
#include "Vehiculo.h"

class VehiculoArchivo {
private:
 Archivo _archivo;
public:
 VehiculoArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, Vehiculo &reg) const;
 bool guardar(const Vehiculo &reg) const;
 bool modificar(int pos, const Vehiculo &reg) const;
 int buscarPorId(int id) const;
};
#endif
