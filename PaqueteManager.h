#ifndef PAQUETEMANAGER_H
#define PAQUETEMANAGER_H
#include "PaqueteArchivo.h"
#include "DetallePaqueteArchivo.h"

class PaqueteManager {
private:
 PaqueteArchivo _archivo;
 DetallePaqueteArchivo _archivoDetalle;
 void mostrar(const Paquete &r);
 void cargarCampos(Paquete &r, bool modificar);
 void mostrarDetalle(const DetallePaquete &r);
public:
 void cargar();
 void listar();
 void consultar();
 void baja();
 bool existe(int id);
 void cargarDetalle();
 void listarDetalle();
 void consultarDetalle();
 void confirmarPacking();
};
#endif
