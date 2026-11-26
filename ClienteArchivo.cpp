#include "ClienteArchivo.h"

ClienteArchivo::ClienteArchivo() : _archivo("Clientes.dat", sizeof(Cliente)) {}
int ClienteArchivo::cantidad() const {return _archivo.cantidad();}
bool ClienteArchivo::leer(int pos, Cliente &reg) const {return _archivo.leer(pos, &reg);}
bool ClienteArchivo::guardar(const Cliente &reg) const {return _archivo.guardar(&reg);}
bool ClienteArchivo::modificar(int pos, const Cliente &reg) const {return _archivo.modificar(pos, &reg);}
int ClienteArchivo::buscarPorId(int id) const {
 Cliente reg;
 int pos;
 return _archivo.buscarPorId(id, pos, &reg) ? pos : -1;
}

const char *ClienteArchivo::getNombre() const {return _archivo.getNombre();}
