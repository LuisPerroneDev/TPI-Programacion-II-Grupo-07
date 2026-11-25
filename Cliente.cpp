
#include "Cliente.h"
#include <cstring>

Cliente::Cliente() {
 _idCliente=0;
 std::memset(_razonSocial,0,sizeof(_razonSocial));
 std::memset(_cuit,0,sizeof(_cuit));
 std::memset(_telefono,0,sizeof(_telefono));
 std::memset(_email,0,sizeof(_email));
 std::memset(_domicilio,0,sizeof(_domicilio));
 _eliminado=false;
}
int Cliente::getIdCliente() const {return _idCliente;}
void Cliente::setIdCliente(int valor) {_idCliente=valor;}
const char *Cliente::getRazonSocial() const {return _razonSocial;}
void Cliente::setRazonSocial(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_razonSocial, valor, sizeof(_razonSocial)-1);
 _razonSocial[sizeof(_razonSocial)-1]='\0';
}
const char *Cliente::getCuit() const {return _cuit;}
void Cliente::setCuit(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_cuit, valor, sizeof(_cuit)-1);
 _cuit[sizeof(_cuit)-1]='\0';
}
const char *Cliente::getTelefono() const {return _telefono;}
void Cliente::setTelefono(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_telefono, valor, sizeof(_telefono)-1);
 _telefono[sizeof(_telefono)-1]='\0';
}
const char *Cliente::getEmail() const {return _email;}
void Cliente::setEmail(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_email, valor, sizeof(_email)-1);
 _email[sizeof(_email)-1]='\0';
}
const char *Cliente::getDomicilio() const {return _domicilio;}
void Cliente::setDomicilio(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_domicilio, valor, sizeof(_domicilio)-1);
 _domicilio[sizeof(_domicilio)-1]='\0';
}
bool Cliente::getEliminado() const {return _eliminado;}
void Cliente::setEliminado(bool valor) {_eliminado=valor;}

void Cliente::darDeBaja(){
    _eliminado = true;
}
void Cliente::darDeAlta(){
    _eliminado = false;

}
