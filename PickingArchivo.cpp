#include "PickingArchivo.h"

PickingArchivo::PickingArchivo() : _archivo("Picking.dat", sizeof(Picking)) {}
int PickingArchivo::cantidad() const {return _archivo.cantidad();}
bool PickingArchivo::leer(int pos, Picking &reg) const {return _archivo.leer(pos, &reg);}
bool PickingArchivo::guardar(const Picking &reg) const {return _archivo.guardar(&reg);}
bool PickingArchivo::modificar(int pos, const Picking &reg) const {return _archivo.modificar(pos, &reg);}
int PickingArchivo::buscarPorId(int id) const {
 Picking reg;
 int pos;
 return _archivo.buscarPorId(id, pos, &reg) ? pos : -1;
}

const char *PickingArchivo::getNombre() const {return _archivo.getNombre();}
