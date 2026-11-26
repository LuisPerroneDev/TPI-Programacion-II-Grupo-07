#include "PaqueteArchivo.h"

PaqueteArchivo::PaqueteArchivo() : _archivo("Paquetes.dat", sizeof(Paquete)) {}
int PaqueteArchivo::cantidad() const {return _archivo.cantidad();}
bool PaqueteArchivo::leer(int pos, Paquete &reg) const {return _archivo.leer(pos, &reg);}
bool PaqueteArchivo::guardar(const Paquete &reg) const {return _archivo.guardar(&reg);}
bool PaqueteArchivo::modificar(int pos, const Paquete &reg) const {return _archivo.modificar(pos, &reg);}
int PaqueteArchivo::buscarPorId(int id) const {
 Paquete reg;
 int pos;
 return _archivo.buscarPorId(id, pos, &reg) ? pos : -1;
}

const char *PaqueteArchivo::getNombre() const {return _archivo.getNombre();}
