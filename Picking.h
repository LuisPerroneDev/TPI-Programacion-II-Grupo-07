
#ifndef PICKING_H
#define PICKING_H
#include "Fecha.h"

class Picking {
public:
 enum Estado { INICIADO = 0, CONFIRMADO = 1, CANCELADO = 2 };

private:
 int _idPicking;
 int _idPedido;
 Fecha _fechaInicio;
 Fecha _fechaFin;
 int _estado;
public:
 Picking();
 int getIdPicking() const;
 void setIdPicking(int valor);
 int getIdPedido() const;
 void setIdPedido(int valor);
 Fecha getFechaInicio() const;
 void setFechaInicio(Fecha valor);
 Fecha getFechaFin() const;
 void setFechaFin(Fecha valor);
 int getEstado() const;
 void setEstado(int valor);
 bool iniciar(Fecha fechaInicio);
 bool confirmar(Fecha fechaFin);
 bool cancelar();
};
#endif

