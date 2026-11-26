#ifndef ENTREGAARCHIVO_H
#define ENTREGAARCHIVO_H
#include "Archivo.h"
#include "Entrega.h"

class EntregaArchivo {
private:
 Archivo _archivo;
public:
 EntregaArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, Entrega &reg) const;
 bool guardar(const Entrega &reg) const;
 bool modificar(int pos, const Entrega &reg) const;
 int buscarPorId(int id) const;
};
#endif
