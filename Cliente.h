
#ifndef CLIENTE_H
#define CLIENTE_H
#include "Fecha.h"

class Cliente {
private:
 int _idCliente;
 char _razonSocial[50];
 char _cuit[14];
 char _telefono[20];
 char _email[50];
 char _domicilio[100];
 bool _eliminado;
public:
 Cliente();
 int getIdCliente() const;
 void setIdCliente(int valor);
 const char *getRazonSocial() const;
 void setRazonSocial(const char *valor);
 const char *getCuit() const;
 void setCuit(const char *valor);
 const char *getTelefono() const;
 void setTelefono(const char *valor);
 const char *getEmail() const;
 void setEmail(const char *valor);
 const char *getDomicilio() const;
 void setDomicilio(const char *valor);
 bool getEliminado() const;
 void setEliminado(bool valor);
 void darDeBaja();
 void darDeAlta();
};
#endif

