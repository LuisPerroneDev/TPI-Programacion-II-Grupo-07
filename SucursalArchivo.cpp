#include "SucursalArchivo.h"

SucursalArchivo::SucursalArchivo() : _archivo("Sucursales.dat", sizeof(Sucursal)) {}
int SucursalArchivo::cantidad() const {return _archivo.cantidad();}
bool SucursalArchivo::leer(int pos, Sucursal &reg) const {return _archivo.leer(pos, &reg);}
bool SucursalArchivo::guardar(const Sucursal &reg) const {return _archivo.guardar(&reg);}
bool SucursalArchivo::modificar(int pos, const Sucursal &reg) const {return _archivo.modificar(pos, &reg);}
int SucursalArchivo::buscarPorId(int id) const {
 Sucursal reg;
 int pos;
 return _archivo.buscarPorId(id, pos, &reg) ? pos : -1;
}

const char *SucursalArchivo::getNombre() const {return _archivo.getNombre();}
