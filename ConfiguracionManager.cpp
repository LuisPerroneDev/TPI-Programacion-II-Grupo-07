#include "ConfiguracionManager.h"

bool ConfiguracionManager::copiarArchivo(const char *origen, const char *destino) {
 return false;
}
void ConfiguracionManager::csvTexto(FILE *f, const char *s) {}
void ConfiguracionManager::csvFecha(FILE *f, const Fecha &d) {}
void ConfiguracionManager::csv(FILE *f, const Cliente &r) {}
void ConfiguracionManager::csv(FILE *f, const Sucursal &r) {}
void ConfiguracionManager::csv(FILE *f, const Producto &r) {}
void ConfiguracionManager::csv(FILE *f, const Recepcion &r) {}
void ConfiguracionManager::csv(FILE *f, const DetalleRecepcion &r) {}
void ConfiguracionManager::csv(FILE *f, const Pedido &r) {}
void ConfiguracionManager::csv(FILE *f, const DetallePedido &r) {}
void ConfiguracionManager::csv(FILE *f, const Picking &r) {}
void ConfiguracionManager::csv(FILE *f, const DetallePicking &r) {}
void ConfiguracionManager::csv(FILE *f, const Paquete &r) {}
void ConfiguracionManager::csv(FILE *f, const DetallePaquete &r) {}
void ConfiguracionManager::csv(FILE *f, const Chofer &r) {}
void ConfiguracionManager::csv(FILE *f, const Vehiculo &r) {}
void ConfiguracionManager::csv(FILE *f, const Entrega &r) {}
void ConfiguracionManager::respaldar() {}
void ConfiguracionManager::restaurar() {}
void ConfiguracionManager::exportarCsv() {}
