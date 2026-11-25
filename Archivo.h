
#ifndef ARCHIVO_H
#define ARCHIVO_H

class Archivo {
private:
    const char *_nombre;
    int _tamRegistro;
public:
    Archivo(const char *nombre,int tamRegistro);
    int cantidad() const;
    bool leer(int posicion,void *registro) const;
    bool guardar(const void *registro) const;
    bool modificar(int posicion,const void *registro) const;
    bool buscarPorId(int id,int &posicion,void *registro) const;
    const char *getNombre() const;
};

#endif

