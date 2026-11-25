

#include "DetallePicking.h"
#include <cstring>

DetallePicking::DetallePicking() {
 _idPicking=0;
 _idProducto=0;
 _cantidad=0;
}
int DetallePicking::getIdPicking() const {return _idPicking;}
void DetallePicking::setIdPicking(int valor) {_idPicking=valor;}
int DetallePicking::getIdProducto() const {return _idProducto;}
void DetallePicking::setIdProducto(int valor) {_idProducto=valor;}
int DetallePicking::getCantidad() const {return _cantidad;}
void DetallePicking::setCantidad(int valor) {_cantidad=valor;}
