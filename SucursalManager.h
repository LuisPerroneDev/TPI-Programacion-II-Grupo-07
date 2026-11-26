#ifndef SUCURSALMANAGER_H
#define SUCURSALMANAGER_H
#include "SucursalArchivo.h"

class SucursalManager {
private:
 SucursalArchivo _archivo;
 void cargarCampos(Sucursal &r, bool modificar);
public:
 void mostrar(const Sucursal &r);
 void cargar();
 void listar();
 void consultar();
 void baja();
 bool existe(int id);
};
#endif
