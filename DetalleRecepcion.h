
#ifndef DETALLERECEPCION_H
#define DETALLERECEPCION_H
#include "Fecha.h"

class DetalleRecepcion {
private:
 int _idRecepcion;
 int _idProducto;
 int _cantidad;
public:
 DetalleRecepcion();
 int getIdRecepcion() const;
 void setIdRecepcion(int valor);
 int getIdProducto() const;
 void setIdProducto(int valor);
 int getCantidad() const;
 void setCantidad(int valor);
};
#endif

