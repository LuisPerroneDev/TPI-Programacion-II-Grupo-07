
#include "Recepcion.h"
#include <cstring>

Recepcion::Recepcion() {
 _idRecepcion=0;
 _idCliente=0;
 _idSucursal=0;
 _fecha=Fecha();
 _estado=0;
 _eliminado=false;
}
int Recepcion::getIdRecepcion() const {return _idRecepcion;}
void Recepcion::setIdRecepcion(int valor) {_idRecepcion=valor;}
int Recepcion::getIdCliente() const {return _idCliente;}
void Recepcion::setIdCliente(int valor) {_idCliente=valor;}
int Recepcion::getIdSucursal() const {return _idSucursal;}
void Recepcion::setIdSucursal(int valor) {_idSucursal=valor;}
Fecha Recepcion::getFecha() const {return _fecha;}
void Recepcion::setFecha(Fecha valor) {_fecha=valor;}
int Recepcion::getEstado() const {return _estado;}
void Recepcion::setEstado(int valor) {_estado=valor;}
bool Recepcion::getEliminado() const {return _eliminado;}
void Recepcion::setEliminado(bool valor) {_eliminado=valor;}


bool Recepcion::confirmar(){
 if(_estado!=PENDIENTE)return false;
 _estado=CONFIRMADA;
 return true;
}
bool Recepcion::anular(){
 if(_estado!=PENDIENTE)return false;
 _eliminado=true;
 return true;
}
