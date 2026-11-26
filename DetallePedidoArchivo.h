#ifndef DETALLEPEDIDOARCHIVO_H
#define DETALLEPEDIDOARCHIVO_H
#include "Archivo.h"
#include "DetallePedido.h"

class DetallePedidoArchivo {
private:
 Archivo _archivo;
public:
 DetallePedidoArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, DetallePedido &reg) const;
 bool guardar(const DetallePedido &reg) const;
 bool modificar(int pos, const DetallePedido &reg) const;
};
#endif
