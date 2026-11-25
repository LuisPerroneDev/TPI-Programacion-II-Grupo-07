
#include "Archivo.h"
#include <cstdio>

Archivo::Archivo(const char *nombre,int tam):
    _nombre(nombre),_tamRegistro(tam){}

const char *Archivo::getNombre() const {
    return _nombre;
}

int Archivo::cantidad() const {
    FILE *f=std::fopen(_nombre,"rb");
    if(f==nullptr)return 0;
    if(std::fseek(f,0,SEEK_END)!=0){
        std::fclose(f);
        return 0;
    }
    long bytes=std::ftell(f);
    std::fclose(f);
    return bytes<0?0:static_cast<int>(bytes/_tamRegistro);
}

bool Archivo::leer(int pos,void *reg) const {
    if(pos<0 || pos>=cantidad())return false;
    FILE *f=std::fopen(_nombre,"rb");
    if(f==nullptr)return false;
    bool ok=std::fseek(f,static_cast<long>(pos)*_tamRegistro,SEEK_SET)==0
        && std::fread(reg,_tamRegistro,1,f)==1;
    std::fclose(f);
    return ok;
}

bool Archivo::guardar(const void *reg) const {
    FILE *f=std::fopen(_nombre,"ab");
    if(f==nullptr)return false;
    bool ok=std::fwrite(reg,_tamRegistro,1,f)==1;
    if(std::fclose(f)!=0)ok=false;
    return ok;
}

bool Archivo::modificar(int pos,const void *reg) const {
    if(pos<0 || pos>=cantidad())return false;
    FILE *f=std::fopen(_nombre,"rb+");
    if(f==nullptr)return false;
    bool ok=std::fseek(f,static_cast<long>(pos)*_tamRegistro,SEEK_SET)==0
        && std::fwrite(reg,_tamRegistro,1,f)==1;
    if(std::fclose(f)!=0)ok=false;
    return ok;
}

bool Archivo::buscarPorId(int id,int &pos,void *reg) const {
    FILE *f=std::fopen(_nombre,"rb");
    if(f==nullptr)return false;
    int i=0;
    bool ok=false;
    while(std::fread(reg,_tamRegistro,1,f)==1){
        if(*static_cast<int*>(reg)==id){
            pos=i;
            ok=true;
            break;
        }
        ++i;
    }
    std::fclose(f);
    return ok;
}

