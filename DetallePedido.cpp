
#include "DetallePedido.h"
#include <cstring>

DetallePedido::DetallePedido() {
 _idPedido=0;
 _idProducto=0;
 _cantidad=0;
}
int DetallePedido::getIdPedido() const {return _idPedido;}
void DetallePedido::setIdPedido(int valor) {_idPedido=valor;}
int DetallePedido::getIdProducto() const {return _idProducto;}
void DetallePedido::setIdProducto(int valor) {_idProducto=valor;}
int DetallePedido::getCantidad() const {return _cantidad;}
void DetallePedido::setCantidad(int valor) {_cantidad=valor;}

