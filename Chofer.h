
#ifndef CHOFER_H
#define CHOFER_H
#include "Fecha.h"

class Chofer {
private:
 int _idChofer;
 int _dni;
 char _nombre[30];
 char _apellido[30];
 char _telefono[20];
 bool _eliminado;
public:
 Chofer();
 int getIdChofer() const;
 void setIdChofer(int valor);
 int getDni() const;
 void setDni(int valor);
 const char *getNombre() const;
 void setNombre(const char *valor);
 const char *getApellido() const;
 void setApellido(const char *valor);
 const char *getTelefono() const;
 void setTelefono(const char *valor);
 bool getEliminado() const;
 void setEliminado(bool valor);
 void darDeBaja();
 void darDeAlta();
};
#endif

