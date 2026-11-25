
#include "DetallePaquete.h"
#include <cstring>

DetallePaquete::DetallePaquete() {
 _idPaquete=0;
 _idProducto=0;
 _cantidad=0;
}
int DetallePaquete::getIdPaquete() const {return _idPaquete;}
void DetallePaquete::setIdPaquete(int valor) {_idPaquete=valor;}
int DetallePaquete::getIdProducto() const {return _idProducto;}
void DetallePaquete::setIdProducto(int valor) {_idProducto=valor;}
int DetallePaquete::getCantidad() const {return _cantidad;}
void DetallePaquete::setCantidad(int valor) {_cantidad=valor;}

