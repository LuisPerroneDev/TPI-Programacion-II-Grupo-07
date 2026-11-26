#include "DetallePickingArchivo.h"

DetallePickingArchivo::DetallePickingArchivo() : _archivo("DetallePicking.dat", sizeof(DetallePicking)) {}
int DetallePickingArchivo::cantidad() const {return _archivo.cantidad();}
bool DetallePickingArchivo::leer(int pos, DetallePicking &reg) const {return _archivo.leer(pos, &reg);}
bool DetallePickingArchivo::guardar(const DetallePicking &reg) const {return _archivo.guardar(&reg);}
bool DetallePickingArchivo::modificar(int pos, const DetallePicking &reg) const {return _archivo.modificar(pos, &reg);}

const char *DetallePickingArchivo::getNombre() const {return _archivo.getNombre();}
