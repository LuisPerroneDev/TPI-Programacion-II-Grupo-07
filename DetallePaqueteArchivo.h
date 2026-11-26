#ifndef DETALLEPAQUETEARCHIVO_H
#define DETALLEPAQUETEARCHIVO_H
#include "Archivo.h"
#include "DetallePaquete.h"

class DetallePaqueteArchivo {
private:
 Archivo _archivo;
public:
 DetallePaqueteArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, DetallePaquete &reg) const;
 bool guardar(const DetallePaquete &reg) const;
 bool modificar(int pos, const DetallePaquete &reg) const;
};
#endif
