
#ifndef PEDIDO_H
#define PEDIDO_H
#include "Fecha.h"

class Pedido {
public:
 enum Estado { RECIBIDO = 0, EN_PREPARACION = 1, PICKING_COMPLETADO = 2,
               PACKING_COMPLETADO = 3, PREPARADO = 4, DESPACHADO = 5, ENTREGADO = 6 };

private:
 int _idPedido;
 int _idCliente;
 int _idSucursal;
 Fecha _fecha;
 char _nombreDestinatario[50];
 char _direccionDestinatario[100];
 char _telefonoDestinatario[20];
 int _estado;
 bool _eliminado;
public:
 Pedido();
 int getIdPedido() const;
 void setIdPedido(int valor);
 int getIdCliente() const;
 void setIdCliente(int valor);
 int getIdSucursal() const;
 void setIdSucursal(int valor);
 Fecha getFecha() const;
 void setFecha(Fecha valor);
 const char *getNombreDestinatario() const;
 void setNombreDestinatario(const char *valor);
 const char *getDireccionDestinatario() const;
 void setDireccionDestinatario(const char *valor);
 const char *getTelefonoDestinatario() const;
 void setTelefonoDestinatario(const char *valor);
 int getEstado() const;
 void setEstado(int valor);
 bool getEliminado() const;
 void setEliminado(bool valor);
 bool cambiarEstado(int nuevoEstado);
 bool cancelar();
};
#endif

