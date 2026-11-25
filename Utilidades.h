#pragma once
#include "Fecha.h"

int pedirEntero(const char *texto);
float pedirReal(const char *texto);
void pedirTexto(const char *titulo,char *destino,int capacidad);
Fecha pedirFecha(const char *titulo);
void mostrarFecha(const Fecha &f);
