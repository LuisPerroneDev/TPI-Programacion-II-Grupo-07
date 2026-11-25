
#ifndef SUCURSAL_H
#define SUCURSAL_H
#include "Fecha.h"
class Sucursal {
private:
 int _idSucursal;
 char _nombre[50];
 char _direccion[100];
 char _localidad[50];
 char _provincia[50];
 bool _eliminado;
public:
 Sucursal();
 int getIdSucursal() const;
 void setIdSucursal(int valor);
 const char *getNombre() const;
 void setNombre(const char *valor);
 const char *getDireccion() const;
 void setDireccion(const char *valor);
 const char *getLocalidad() const;
 void setLocalidad(const char *valor);
 const char *getProvincia() const;
 void setProvincia(const char *valor);
 bool getEliminado() const;
 void setEliminado(bool valor);
 void darDeBaja();
 void darDeAlta();
};
#endif

