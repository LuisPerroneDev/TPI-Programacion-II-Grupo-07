
#ifndef PAQUETE_H
#define PAQUETE_H
#include "Fecha.h"

class Paquete {
public:
 enum Estado { PREPARADO = 0, DESPACHADO = 1, ENTREGADO = 2 };

private:
 int _idPaquete;
 int _idPedido;
 int _numeroBulto;
 float _peso;
 int _estado;
 bool _eliminado;
public:
 Paquete();
 int getIdPaquete() const;
 void setIdPaquete(int valor);
 int getIdPedido() const;
 void setIdPedido(int valor);
 int getNumeroBulto() const;
 void setNumeroBulto(int valor);
 float getPeso() const;
 void setPeso(float valor);
 int getEstado() const;
 void setEstado(int valor);
 bool getEliminado() const;
 void setEliminado(bool valor);
 bool cerrar(float peso);
 bool despachar();
 bool marcarEntregado();
};
#endif

