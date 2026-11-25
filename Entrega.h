
#ifndef ENTREGA_H
#define ENTREGA_H
#include "Fecha.h"

class Entrega {
public:
 enum Estado { NO_REALIZADA = 0, EXITOSA = 1 };

private:
 int _idEntrega;
 int _idPaquete;
 int _idChofer;
 int _idVehiculo;
 Fecha _fecha;
 int _estado;
 char _motivo[100];
public:
 Entrega();
 int getIdEntrega() const;
 void setIdEntrega(int valor);
 int getIdPaquete() const;
 void setIdPaquete(int valor);
 int getIdChofer() const;
 void setIdChofer(int valor);
 int getIdVehiculo() const;
 void setIdVehiculo(int valor);
 Fecha getFecha() const;
 void setFecha(Fecha valor);
 int getEstado() const;
 void setEstado(int valor);
 const char *getMotivo() const;
 void setMotivo(const char *valor);
 bool asignar(int idChofer, int idVehiculo);
 bool registrarExitosa();
 bool registrarFallida(const char *motivo);
 bool fueExitosa() const;
};
#endif

