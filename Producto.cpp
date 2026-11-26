
#include "Producto.h"
#include <cstring>

Producto::Producto() {
 _idProducto=0;
 _idCliente=0;
 _idSucursal=0;
 std::memset(_sku,0,sizeof(_sku));
 std::memset(_descripcion,0,sizeof(_descripcion));
 _stock=0;
 std::memset(_ubicacion,0,sizeof(_ubicacion));
 _stockBloqueado=0;
 _eliminado=false;
}
int Producto::getIdProducto() const {return _idProducto;}
void Producto::setIdProducto(int valor) {_idProducto=valor;}
int Producto::getIdCliente() const {return _idCliente;}
void Producto::setIdCliente(int valor) {_idCliente=valor;}
int Producto::getIdSucursal() const {return _idSucursal;}
void Producto::setIdSucursal(int valor) {_idSucursal=valor;}
const char *Producto::getSku() const {return _sku;}
void Producto::setSku(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_sku, valor, sizeof(_sku)-1);
 _sku[sizeof(_sku)-1]='\0';
}
const char *Producto::getDescripcion() const {return _descripcion;}
void Producto::setDescripcion(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_descripcion, valor, sizeof(_descripcion)-1);
 _descripcion[sizeof(_descripcion)-1]='\0';
}
int Producto::getStock() const {return _stock;}
void Producto::setStock(int valor) {_stock=valor;}
const char *Producto::getUbicacion() const {return _ubicacion;}
void Producto::setUbicacion(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_ubicacion, valor, sizeof(_ubicacion)-1);
 _ubicacion[sizeof(_ubicacion)-1]='\0';
}
int Producto::getStockBloqueado() const {return _stockBloqueado;}
void Producto::setStockBloqueado(int valor) {_stockBloqueado=valor;}
bool Producto::getEliminado() const {return _eliminado;}
void Producto::setEliminado(bool valor) {_eliminado=valor;}
int Producto::getStockDisponible() const {return _stock-_stockBloqueado;}


void Producto::ingresarStock(int cantidad){
 if(cantidad>0)_stock+=cantidad;
}
bool Producto::descontarStock(int cantidad){
 if(cantidad<=0||cantidad>getStockDisponible())return false;
 _stock-=cantidad;
 return true;
}
bool Producto::bloquearStock(int cantidad){
 if(cantidad<0||_stockBloqueado+cantidad>_stock)return false;
 _stockBloqueado+=cantidad;
 return true;
}
bool Producto::desbloquearStock(int cantidad){
 if(cantidad<0||cantidad>_stockBloqueado)return false;
 _stockBloqueado-=cantidad;
 return true;
}
int Producto::getEstadoProducto() const {
 if(_stock==0)return SIN_STOCK;
 if(getStockDisponible()==0)return BLOQUEADO;
 return DISPONIBLE;
}
