
#include "Pedido.h"
#include <cstring>

Pedido::Pedido() {
 _idPedido=0;
 _idCliente=0;
 _idSucursal=0;
 _fecha=Fecha();
 std::memset(_nombreDestinatario,0,sizeof(_nombreDestinatario));
 std::memset(_direccionDestinatario,0,sizeof(_direccionDestinatario));
 std::memset(_telefonoDestinatario,0,sizeof(_telefonoDestinatario));
 _estado=0;
 _eliminado=false;
}
int Pedido::getIdPedido() const {return _idPedido;}
void Pedido::setIdPedido(int valor) {_idPedido=valor;}
int Pedido::getIdCliente() const {return _idCliente;}
void Pedido::setIdCliente(int valor) {_idCliente=valor;}
int Pedido::getIdSucursal() const {return _idSucursal;}
void Pedido::setIdSucursal(int valor) {_idSucursal=valor;}
Fecha Pedido::getFecha() const {return _fecha;}
void Pedido::setFecha(Fecha valor) {_fecha=valor;}
const char *Pedido::getNombreDestinatario() const {return _nombreDestinatario;}
void Pedido::setNombreDestinatario(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_nombreDestinatario, valor, sizeof(_nombreDestinatario)-1);
 _nombreDestinatario[sizeof(_nombreDestinatario)-1]='\0';
}
const char *Pedido::getDireccionDestinatario() const {return _direccionDestinatario;}
void Pedido::setDireccionDestinatario(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_direccionDestinatario, valor, sizeof(_direccionDestinatario)-1);
 _direccionDestinatario[sizeof(_direccionDestinatario)-1]='\0';
}
const char *Pedido::getTelefonoDestinatario() const {return _telefonoDestinatario;}
void Pedido::setTelefonoDestinatario(const char *valor) {
 if(valor==nullptr) valor="";
 std::strncpy(_telefonoDestinatario, valor, sizeof(_telefonoDestinatario)-1);
 _telefonoDestinatario[sizeof(_telefonoDestinatario)-1]='\0';
}
int Pedido::getEstado() const {return _estado;}
void Pedido::setEstado(int valor) {_estado=valor;}
bool Pedido::getEliminado() const {return _eliminado;}
void Pedido::setEliminado(bool valor) {_eliminado=valor;}


bool Pedido::cambiarEstado(int nuevoEstado){
 if(nuevoEstado<RECIBIDO||nuevoEstado>ENTREGADO)return false;
 _estado=nuevoEstado;
 return true;
}
bool Pedido::cancelar(){
 if(_estado!=RECIBIDO)return false;
 _eliminado=true;
 return true;
}
