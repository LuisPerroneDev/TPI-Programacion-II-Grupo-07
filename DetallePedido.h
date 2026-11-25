
#ifndef DETALLEPEDIDO_H
#define DETALLEPEDIDO_H
#include "Fecha.h"

class DetallePedido {
private:
 int _idPedido;
 int _idProducto;
 int _cantidad;
public:
 DetallePedido();
 int getIdPedido() const;
 void setIdPedido(int valor);
 int getIdProducto() const;
 void setIdProducto(int valor);
 int getCantidad() const;
 void setCantidad(int valor);
};
#endif

