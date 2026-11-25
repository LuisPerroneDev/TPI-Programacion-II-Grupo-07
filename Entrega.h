
#ifndef ENTREGA_H
#define ENTREGA_H
#include "Fecha.h"

class Entrega {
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
};
#endif

