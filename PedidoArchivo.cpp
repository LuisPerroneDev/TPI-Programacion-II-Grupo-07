#include "PedidoArchivo.h"

PedidoArchivo::PedidoArchivo() : _archivo("Pedidos.dat", sizeof(Pedido)) {}
int PedidoArchivo::cantidad() const {return _archivo.cantidad();}
bool PedidoArchivo::leer(int pos, Pedido &reg) const {return _archivo.leer(pos, &reg);}
bool PedidoArchivo::guardar(const Pedido &reg) const {return _archivo.guardar(&reg);}
bool PedidoArchivo::modificar(int pos, const Pedido &reg) const {return _archivo.modificar(pos, &reg);}
int PedidoArchivo::buscarPorId(int id) const {
 Pedido reg;
 int pos;
 return _archivo.buscarPorId(id, pos, &reg) ? pos : -1;
}

const char *PedidoArchivo::getNombre() const {return _archivo.getNombre();}
