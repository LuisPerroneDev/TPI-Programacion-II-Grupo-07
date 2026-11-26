#include "VehiculoArchivo.h"

VehiculoArchivo::VehiculoArchivo() : _archivo("Vehiculos.dat", sizeof(Vehiculo)) {}
int VehiculoArchivo::cantidad() const {return _archivo.cantidad();}
bool VehiculoArchivo::leer(int pos, Vehiculo &reg) const {return _archivo.leer(pos, &reg);}
bool VehiculoArchivo::guardar(const Vehiculo &reg) const {return _archivo.guardar(&reg);}
bool VehiculoArchivo::modificar(int pos, const Vehiculo &reg) const {return _archivo.modificar(pos, &reg);}
int VehiculoArchivo::buscarPorId(int id) const {
 Vehiculo reg;
 int pos;
 return _archivo.buscarPorId(id, pos, &reg) ? pos : -1;
}

const char *VehiculoArchivo::getNombre() const {return _archivo.getNombre();}
