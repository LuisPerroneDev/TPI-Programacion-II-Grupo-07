#ifndef PEDIDOARCHIVO_H
#define PEDIDOARCHIVO_H
#include "Archivo.h"
#include "Pedido.h"

class PedidoArchivo {
private:
 Archivo _archivo;
public:
 PedidoArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, Pedido &reg) const;
 bool guardar(const Pedido &reg) const;
 bool modificar(int pos, const Pedido &reg) const;
 int buscarPorId(int id) const;
};
#endif
