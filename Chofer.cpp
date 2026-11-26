
#include "Chofer.h"
#include <cstring>

Chofer::Chofer() {
 _idChofer=0;
 _dni=0;
 std::memset(_nombre,0,sizeof(_nombre));
 std::memset(_apellido,0,sizeof(_apellido));
 std::memset(_telefono,0,sizeof(_telefono));
 _eliminado=false;
}
int Chofer::getIdChofer() const {return _idChofer;}
void Chofer::setIdChofer(int valor) {_idChofer=valor;}
int Chofer::getDni() const {return _dni;}
void Chofer::setDni(int valor) {_dni=valor;}
const char *Chofer::getNombre() const {return _nombre;}
void Chofer::setNombre(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_nombre, valor, sizeof(_nombre)-1);
 _nombre[sizeof(_nombre)-1]='\0';
}
const char *Chofer::getApellido() const {return _apellido;}
void Chofer::setApellido(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_apellido, valor, sizeof(_apellido)-1);
 _apellido[sizeof(_apellido)-1]='\0';
}
const char *Chofer::getTelefono() const {return _telefono;}
void Chofer::setTelefono(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_telefono, valor, sizeof(_telefono)-1);
 _telefono[sizeof(_telefono)-1]='\0';
}
bool Chofer::getEliminado() const {return _eliminado;}
void Chofer::setEliminado(bool valor) {_eliminado=valor;}


void Chofer::darDeBaja(){_eliminado=true;}
void Chofer::darDeAlta(){_eliminado=false;}
