#ifndef CLIENTEMANAGER_H
#define CLIENTEMANAGER_H
#include "ClienteArchivo.h"

class ClienteManager {
private:
 ClienteArchivo _archivo;
 void mostrar(const Cliente &r);
 void cargarCampos(Cliente &r, bool modificar);
public:
 void cargar();
 void listar();
 void consultar();
 void baja();
 bool existe(int id);
};
#endif
