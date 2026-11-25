
#ifndef DETALLEPAQUETE_H
#define DETALLEPAQUETE_H
#include "Fecha.h"

class DetallePaquete {
private:
 int _idPaquete;
 int _idProducto;
 int _cantidad;
public:
 DetallePaquete();
 int getIdPaquete() const;
 void setIdPaquete(int valor);
 int getIdProducto() const;
 void setIdProducto(int valor);
 int getCantidad() const;
 void setCantidad(int valor);
};
#endif

