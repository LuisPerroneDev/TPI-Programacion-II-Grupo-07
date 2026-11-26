
#include "Sucursal.h"
#include <cstring>

Sucursal::Sucursal() {
 _idSucursal=0;
 std::memset(_nombre,0,sizeof(_nombre));
 std::memset(_direccion,0,sizeof(_direccion));
 std::memset(_localidad,0,sizeof(_localidad));
 std::memset(_provincia,0,sizeof(_provincia));
 _eliminado=false;
}
int Sucursal::getIdSucursal() const {return _idSucursal;}
void Sucursal::setIdSucursal(int valor) {_idSucursal=valor;}
const char *Sucursal::getNombre() const {return _nombre;}
void Sucursal::setNombre(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_nombre, valor, sizeof(_nombre)-1);
 _nombre[sizeof(_nombre)-1]='\0';
}
const char *Sucursal::getDireccion() const {return _direccion;}
void Sucursal::setDireccion(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_direccion, valor, sizeof(_direccion)-1);
 _direccion[sizeof(_direccion)-1]='\0';
}
const char *Sucursal::getLocalidad() const {return _localidad;}
void Sucursal::setLocalidad(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_localidad, valor, sizeof(_localidad)-1);
 _localidad[sizeof(_localidad)-1]='\0';
}
const char *Sucursal::getProvincia() const {return _provincia;}
void Sucursal::setProvincia(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_provincia, valor, sizeof(_provincia)-1);
 _provincia[sizeof(_provincia)-1]='\0';
}
bool Sucursal::getEliminado() const {return _eliminado;}
void Sucursal::setEliminado(bool valor) {_eliminado=valor;}


void Sucursal::darDeBaja(){_eliminado=true;}
void Sucursal::darDeAlta(){_eliminado=false;}
