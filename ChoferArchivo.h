#ifndef CHOFERARCHIVO_H
#define CHOFERARCHIVO_H
#include "Archivo.h"
#include "Chofer.h"

class ChoferArchivo {
private:
 Archivo _archivo;
public:
 ChoferArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, Chofer &reg) const;
 bool guardar(const Chofer &reg) const;
 bool modificar(int pos, const Chofer &reg) const;
 int buscarPorId(int id) const;
};
#endif
