#include "RecepcionArchivo.h"

RecepcionArchivo::RecepcionArchivo() : _archivo("Recepciones.dat", sizeof(Recepcion)) {}
int RecepcionArchivo::cantidad() const {return _archivo.cantidad();}
bool RecepcionArchivo::leer(int pos, Recepcion &reg) const {return _archivo.leer(pos, &reg);}
bool RecepcionArchivo::guardar(const Recepcion &reg) const {return _archivo.guardar(&reg);}
bool RecepcionArchivo::modificar(int pos, const Recepcion &reg) const {return _archivo.modificar(pos, &reg);}
int RecepcionArchivo::buscarPorId(int id) const {
 Recepcion reg;
 int pos;
 return _archivo.buscarPorId(id, pos, &reg) ? pos : -1;
}

const char *RecepcionArchivo::getNombre() const {return _archivo.getNombre();}
