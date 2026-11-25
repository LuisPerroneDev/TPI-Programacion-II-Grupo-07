#ifndef ENTREGAMANAGER_H
#define ENTREGAMANAGER_H
#include "EntregaArchivo.h"

class EntregaManager {
private:
 EntregaArchivo _archivo;
 void mostrar(const Entrega &r);
 void cargarCampos(Entrega &r, bool modificar);
public:
 void cargar();
 void listar();
 void consultar();
 bool existe(int id);
 void registrar();
};
#endif
