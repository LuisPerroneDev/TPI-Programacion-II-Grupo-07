#ifndef RECEPCIONARCHIVO_H
#define RECEPCIONARCHIVO_H
#include "Archivo.h"
#include "Recepcion.h"

class RecepcionArchivo {
private:
 Archivo _archivo;
public:
 RecepcionArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, Recepcion &reg) const;
 bool guardar(const Recepcion &reg) const;
 bool modificar(int pos, const Recepcion &reg) const;
 int buscarPorId(int id) const;
};
#endif
