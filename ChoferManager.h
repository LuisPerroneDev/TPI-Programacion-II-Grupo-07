#ifndef CHOFERMANAGER_H
#define CHOFERMANAGER_H
#include "ChoferArchivo.h"

class ChoferManager {
private:
 ChoferArchivo _archivo;
 void cargarCampos(Chofer &r, bool modificar);
public:
 void mostrar(const Chofer &r);
 void cargar();
 void listar();
 void consultar();
 void baja();
 bool existe(int id);
};
#endif
