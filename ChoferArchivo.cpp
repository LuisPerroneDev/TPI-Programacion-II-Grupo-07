#include "ChoferArchivo.h"

ChoferArchivo::ChoferArchivo() : _archivo("Choferes.dat", sizeof(Chofer)) {}
int ChoferArchivo::cantidad() const {return _archivo.cantidad();}
bool ChoferArchivo::leer(int pos, Chofer &reg) const {return _archivo.leer(pos, &reg);}
bool ChoferArchivo::guardar(const Chofer &reg) const {return _archivo.guardar(&reg);}
bool ChoferArchivo::modificar(int pos, const Chofer &reg) const {return _archivo.modificar(pos, &reg);}
int ChoferArchivo::buscarPorId(int id) const {
 Chofer reg;
 int pos;
 return _archivo.buscarPorId(id, pos, &reg) ? pos : -1;
}

const char *ChoferArchivo::getNombre() const {return _archivo.getNombre();}
