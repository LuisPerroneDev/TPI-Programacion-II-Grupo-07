
#include "Picking.h"
#include <cstring>

Picking::Picking() {
 _idPicking=0;
 _idPedido=0;
 _fechaInicio=Fecha();
 _fechaFin=Fecha();
 _estado=0;
}
int Picking::getIdPicking() const {return _idPicking;}
void Picking::setIdPicking(int valor) {_idPicking=valor;}
int Picking::getIdPedido() const {return _idPedido;}
void Picking::setIdPedido(int valor) {_idPedido=valor;}
Fecha Picking::getFechaInicio() const {return _fechaInicio;}
void Picking::setFechaInicio(Fecha valor) {_fechaInicio=valor;}
Fecha Picking::getFechaFin() const {return _fechaFin;}
void Picking::setFechaFin(Fecha valor) {_fechaFin=valor;}
int Picking::getEstado() const {return _estado;}
void Picking::setEstado(int valor) {_estado=valor;}

