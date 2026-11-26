
#include "Vehiculo.h"
#include <cstring>

Vehiculo::Vehiculo() {
 _idVehiculo=0;
 std::memset(_patente,0,sizeof(_patente));
 std::memset(_marca,0,sizeof(_marca));
 std::memset(_modelo,0,sizeof(_modelo));
 _capacidadCarga=0;
 _disponible=false;
 _eliminado=false;
}
int Vehiculo::getIdVehiculo() const {return _idVehiculo;}
void Vehiculo::setIdVehiculo(int valor) {_idVehiculo=valor;}
const char *Vehiculo::getPatente() const {return _patente;}
void Vehiculo::setPatente(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_patente, valor, sizeof(_patente)-1);
 _patente[sizeof(_patente)-1]='\0';
}
const char *Vehiculo::getMarca() const {return _marca;}
void Vehiculo::setMarca(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_marca, valor, sizeof(_marca)-1);
 _marca[sizeof(_marca)-1]='\0';
}
const char *Vehiculo::getModelo() const {return _modelo;}
void Vehiculo::setModelo(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_modelo, valor, sizeof(_modelo)-1);
 _modelo[sizeof(_modelo)-1]='\0';
}
float Vehiculo::getCapacidadCarga() const {return _capacidadCarga;}
void Vehiculo::setCapacidadCarga(float valor) {_capacidadCarga=valor;}
bool Vehiculo::getDisponible() const {return _disponible;}
void Vehiculo::setDisponible(bool valor) {_disponible=valor;}
bool Vehiculo::getEliminado() const {return _eliminado;}
void Vehiculo::setEliminado(bool valor) {_eliminado=valor;}


void Vehiculo::darDeBaja(){_eliminado=true;}
void Vehiculo::darDeAlta(){_eliminado=false;}
