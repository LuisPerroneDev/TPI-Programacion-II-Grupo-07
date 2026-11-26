#ifndef VEHICULOMANAGER_H
#define VEHICULOMANAGER_H
#include "VehiculoArchivo.h"

class VehiculoManager {
private:
 VehiculoArchivo _archivo;
 void cargarCampos(Vehiculo &r, bool modificar);
public:
 void mostrar(const Vehiculo &r);
 void cargar();
 void listar();
 void consultar();
 void baja();
 bool existe(int id);
};
#endif
