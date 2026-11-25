
#ifndef PRODUCTO_H
#define PRODUCTO_H
#include "Fecha.h"
class Producto {
public:
 enum Estado { DISPONIBLE = 1, SIN_STOCK = 2, BLOQUEADO = 3 };

private:
 int _idProducto;
 int _idCliente;
 int _idSucursal;
 char _sku[20];
 char _descripcion[50];
 int _stock;
 char _ubicacion[20];
 int _stockBloqueado;
 bool _eliminado;
public:
 Producto();
 int getIdProducto() const;
 void setIdProducto(int valor);
 int getIdCliente() const;
 void setIdCliente(int valor);
 int getIdSucursal() const;
 void setIdSucursal(int valor);
 const char *getSku() const;
 void setSku(const char *valor);
 const char *getDescripcion() const;
 void setDescripcion(const char *valor);
 int getStock() const;
 void setStock(int valor);
 const char *getUbicacion() const;
 void setUbicacion(const char *valor);
 int getStockBloqueado() const;
 void setStockBloqueado(int valor);
 bool getEliminado() const;
 void setEliminado(bool valor);
 int getStockDisponible() const;
 void ingresarStock(int cantidad);
 bool descontarStock(int cantidad);
 bool bloquearStock(int cantidad);
 bool desbloquearStock(int cantidad);
 int getEstadoProducto() const;
};
#endif

