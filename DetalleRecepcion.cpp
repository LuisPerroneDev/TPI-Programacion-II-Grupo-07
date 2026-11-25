
#include "DetalleRecepcion.h"
#include <cstring>

DetalleRecepcion::DetalleRecepcion() {
 _idRecepcion=0;
 _idProducto=0;
 _cantidad=0;
}
int DetalleRecepcion::getIdRecepcion() const {return _idRecepcion;}
void DetalleRecepcion::setIdRecepcion(int valor) {_idRecepcion=valor;}
int DetalleRecepcion::getIdProducto() const {return _idProducto;}
void DetalleRecepcion::setIdProducto(int valor) {_idProducto=valor;}
int DetalleRecepcion::getCantidad() const {return _cantidad;}
void DetalleRecepcion::setCantidad(int valor) {_cantidad=valor;}

