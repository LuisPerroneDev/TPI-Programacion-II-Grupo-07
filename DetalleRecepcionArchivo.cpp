#include "DetalleRecepcionArchivo.h"

DetalleRecepcionArchivo::DetalleRecepcionArchivo() : _archivo("DetalleRecepciones.dat", sizeof(DetalleRecepcion)) {}
int DetalleRecepcionArchivo::cantidad() const {return _archivo.cantidad();}
bool DetalleRecepcionArchivo::leer(int pos, DetalleRecepcion &reg) const {return _archivo.leer(pos, &reg);}
bool DetalleRecepcionArchivo::guardar(const DetalleRecepcion &reg) const {return _archivo.guardar(&reg);}
bool DetalleRecepcionArchivo::modificar(int pos, const DetalleRecepcion &reg) const {return _archivo.modificar(pos, &reg);}

const char *DetalleRecepcionArchivo::getNombre() const {return _archivo.getNombre();}
