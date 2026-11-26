#include "EntregaArchivo.h"

EntregaArchivo::EntregaArchivo() : _archivo("Entregas.dat", sizeof(Entrega)) {}
int EntregaArchivo::cantidad() const {return _archivo.cantidad();}
bool EntregaArchivo::leer(int pos, Entrega &reg) const {return _archivo.leer(pos, &reg);}
bool EntregaArchivo::guardar(const Entrega &reg) const {return _archivo.guardar(&reg);}
bool EntregaArchivo::modificar(int pos, const Entrega &reg) const {return _archivo.modificar(pos, &reg);}
int EntregaArchivo::buscarPorId(int id) const {
 Entrega reg;
 int pos;
 return _archivo.buscarPorId(id, pos, &reg) ? pos : -1;
}

const char *EntregaArchivo::getNombre() const {return _archivo.getNombre();}
