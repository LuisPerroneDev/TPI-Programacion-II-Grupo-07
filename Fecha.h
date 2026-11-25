
#ifndef FECHA_H
#define FECHA_H

class Fecha {
private:
    int _dia, _mes, _anio;
public:
    Fecha();
    Fecha(int dia, int mes, int anio);
    void establecer(int dia, int mes, int anio);
    int getDia() const;
    int getMes() const;
    int getAnio() const;
    bool esValida() const;
    int comparar(const Fecha &otra) const;
};

#endif

