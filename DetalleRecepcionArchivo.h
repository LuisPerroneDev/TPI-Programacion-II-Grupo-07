#ifndef DETALLERECEPCIONARCHIVO_H
#define DETALLERECEPCIONARCHIVO_H
#include "Archivo.h"
#include "DetalleRecepcion.h"

class DetalleRecepcionArchivo {
private:
 Archivo _archivo;
public:
 DetalleRecepcionArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, DetalleRecepcion &reg) const;
 bool guardar(const DetalleRecepcion &reg) const;
 bool modificar(int pos, const DetalleRecepcion &reg) const;
};
#endif
