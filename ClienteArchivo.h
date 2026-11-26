#ifndef CLIENTEARCHIVO_H
#define CLIENTEARCHIVO_H
#include "Archivo.h"
#include "Cliente.h"

class ClienteArchivo {
private:
 Archivo _archivo;
public:
 ClienteArchivo();
 int cantidad() const;
 const char *getNombre() const;
 bool leer(int pos, Cliente &reg) const;
 bool guardar(const Cliente &reg) const;
 bool modificar(int pos, const Cliente &reg) const;
 int buscarPorId(int id) const;
};
#endif
