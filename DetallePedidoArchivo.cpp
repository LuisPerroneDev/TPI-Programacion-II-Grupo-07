#include "DetallePedidoArchivo.h"

DetallePedidoArchivo::DetallePedidoArchivo() : _archivo("DetallePedidos.dat", sizeof(DetallePedido)) {}
int DetallePedidoArchivo::cantidad() const {return _archivo.cantidad();}
bool DetallePedidoArchivo::leer(int pos, DetallePedido &reg) const {return _archivo.leer(pos, &reg);}
bool DetallePedidoArchivo::guardar(const DetallePedido &reg) const {return _archivo.guardar(&reg);}
bool DetallePedidoArchivo::modificar(int pos, const DetallePedido &reg) const {return _archivo.modificar(pos, &reg);}
