#ifndef PAQUETEARCHIVO_H
#define PAQUETEARCHIVO_H
#include "Archivo.h"
#include "Paquete.h"

class PaqueteArchivo {
private:
 Archivo _archivo;
public:
 PaqueteArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, Paquete &reg) const;
 bool guardar(const Paquete &reg) const;
 bool modificar(int pos, const Paquete &reg) const;
 int buscarPorId(int id) const;
};
#endif
