#include "DetallePaqueteArchivo.h"

DetallePaqueteArchivo::DetallePaqueteArchivo() : _archivo("DetallePaquetes.dat", sizeof(DetallePaquete)) {}
int DetallePaqueteArchivo::cantidad() const {return _archivo.cantidad();}
bool DetallePaqueteArchivo::leer(int pos, DetallePaquete &reg) const {return _archivo.leer(pos, &reg);}
bool DetallePaqueteArchivo::guardar(const DetallePaquete &reg) const {return _archivo.guardar(&reg);}
bool DetallePaqueteArchivo::modificar(int pos, const DetallePaquete &reg) const {return _archivo.modificar(pos, &reg);}

const char *DetallePaqueteArchivo::getNombre() const {return _archivo.getNombre();}
