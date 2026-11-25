
#ifndef VEHICULO_H
#define VEHICULO_H
#include "Fecha.h"

class Vehiculo {
private:
 int _idVehiculo;
 char _patente[10];
 char _marca[30];
 char _modelo[30];
 float _capacidadCarga;
 bool _disponible;
 bool _eliminado;
public:
 Vehiculo();
 int getIdVehiculo() const;
 void setIdVehiculo(int valor);
 const char *getPatente() const;
 void setPatente(const char *valor);
 const char *getMarca() const;
 void setMarca(const char *valor);
 const char *getModelo() const;
 void setModelo(const char *valor);
 float getCapacidadCarga() const;
 void setCapacidadCarga(float valor);
 bool getDisponible() const;
 void setDisponible(bool valor);
 bool getEliminado() const;
 void setEliminado(bool valor);
 void darDeBaja();
 void darDeAlta();
};
#endif

