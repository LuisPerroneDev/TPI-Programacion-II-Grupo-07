#ifndef RECEPCIONMANAGER_H
#define RECEPCIONMANAGER_H
#include "RecepcionArchivo.h"
#include "DetalleRecepcionArchivo.h"

class RecepcionManager {
private:
 RecepcionArchivo _archivo;
 DetalleRecepcionArchivo _archivoDetalle;
 void mostrar(const Recepcion &r);
 void cargarCampos(Recepcion &r, bool modificar);
 void mostrarDetalle(const DetalleRecepcion &r);
public:
 void cargar();
 void listar();
 void consultar();
 void baja();
 bool existe(int id);
 void cargarDetalle();
 void listarDetalle();
 void consultarDetalle();
 void confirmar();
};
#endif
