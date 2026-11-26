
#include "Paquete.h"
#include <cstring>

Paquete::Paquete() {
 _idPaquete=0;
 _idPedido=0;
 _numeroBulto=0;
 _peso=0;
 _estado=0;
 _eliminado=false;
}
int Paquete::getIdPaquete() const {return _idPaquete;}
void Paquete::setIdPaquete(int valor) {_idPaquete=valor;}
int Paquete::getIdPedido() const {return _idPedido;}
void Paquete::setIdPedido(int valor) {_idPedido=valor;}
int Paquete::getNumeroBulto() const {return _numeroBulto;}
void Paquete::setNumeroBulto(int valor) {_numeroBulto=valor;}
float Paquete::getPeso() const {return _peso;}
void Paquete::setPeso(float valor) {_peso=valor;}
int Paquete::getEstado() const {return _estado;}
void Paquete::setEstado(int valor) {_estado=valor;}
bool Paquete::getEliminado() const {return _eliminado;}
void Paquete::setEliminado(bool valor) {_eliminado=valor;}


bool Paquete::cerrar(float peso){
 if(_estado!=PREPARADO||peso<=0)return false;
 _peso=peso;
 return true;
}
bool Paquete::despachar(){
 if(_estado==ENTREGADO)return false;
 _estado=DESPACHADO;
 return true;
}
bool Paquete::marcarEntregado(){
 if(_estado==ENTREGADO)return false;
 _estado=ENTREGADO;
 return true;
}
