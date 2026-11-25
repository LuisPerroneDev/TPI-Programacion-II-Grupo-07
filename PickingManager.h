#ifndef PICKINGMANAGER_H
#define PICKINGMANAGER_H
#include "PickingArchivo.h"
#include "DetallePickingArchivo.h"

class PickingManager {
private:
 PickingArchivo _archivo;
 DetallePickingArchivo _archivoDetalle;
 void mostrar(const Picking &r);
 void cargarCampos(Picking &r, bool modificar);
 void mostrarDetalle(const DetallePicking &r);
public:
 void cargar();
 void listar();
 void consultar();
 bool existe(int id);
 void cargarDetalle();
 void listarDetalle();
 void consultarDetalle();
 void comenzar();
 void confirmar();
};
#endif
