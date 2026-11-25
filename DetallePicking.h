
#ifndef DETALLEPICKING_H
#define DETALLEPICKING_H
#include "Fecha.h"

class DetallePicking {
private:
 int _idPicking;
 int _idProducto;
 int _cantidad;
public:
 DetallePicking();
 int getIdPicking() const;
 void setIdPicking(int valor);
 int getIdProducto() const;
 void setIdProducto(int valor);
 int getCantidad() const;
 void setCantidad(int valor);
};
#endif

