
#ifndef RECEPCION_H
#define RECEPCION_H
#include "Fecha.h"

class Recepcion {
public:
 enum Estado { PENDIENTE = 0, CONFIRMADA = 1 };

private:
 int _idRecepcion;
 int _idCliente;
 int _idSucursal;
 Fecha _fecha;
 int _estado;
 bool _eliminado;
public:
 Recepcion();
 int getIdRecepcion() const;
 void setIdRecepcion(int valor);
 int getIdCliente() const;
 void setIdCliente(int valor);
 int getIdSucursal() const;
 void setIdSucursal(int valor);
 Fecha getFecha() const;
 void setFecha(Fecha valor);
 int getEstado() const;
 void setEstado(int valor);
 bool getEliminado() const;
 void setEliminado(bool valor);
 bool confirmar();
 bool anular();
};
#endif

