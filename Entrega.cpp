
#include "Entrega.h"
#include <cstring>

Entrega::Entrega() {
 _idEntrega=0;
 _idPaquete=0;
 _idChofer=0;
 _idVehiculo=0;
 _fecha=Fecha();
 _estado=0;
 std::memset(_motivo,0,sizeof(_motivo));
}
int Entrega::getIdEntrega() const {return _idEntrega;}
void Entrega::setIdEntrega(int valor) {_idEntrega=valor;}
int Entrega::getIdPaquete() const {return _idPaquete;}
void Entrega::setIdPaquete(int valor) {_idPaquete=valor;}
int Entrega::getIdChofer() const {return _idChofer;}
void Entrega::setIdChofer(int valor) {_idChofer=valor;}
int Entrega::getIdVehiculo() const {return _idVehiculo;}
void Entrega::setIdVehiculo(int valor) {_idVehiculo=valor;}
Fecha Entrega::getFecha() const {return _fecha;}
void Entrega::setFecha(Fecha valor) {_fecha=valor;}
int Entrega::getEstado() const {return _estado;}
void Entrega::setEstado(int valor) {_estado=valor;}
const char *Entrega::getMotivo() const {return _motivo;}
void Entrega::setMotivo(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_motivo, valor, sizeof(_motivo)-1);
 _motivo[sizeof(_motivo)-1]='\0';
}

