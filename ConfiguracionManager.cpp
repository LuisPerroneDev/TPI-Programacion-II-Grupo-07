#include <iostream>
#include "ConfiguracionManager.h"
#include "Utilidades.h"

using namespace std;

const char *ConfiguracionManager::nombreArchivo(int indice) const {
 switch(indice){
  case 0:return _archivoCliente.getNombre();
  case 1:return _archivoSucursal.getNombre();
  case 2:return _archivoProducto.getNombre();
  case 3:return _archivoRecepcion.getNombre();
  case 4:return _archivoDetalleRecepcion.getNombre();
  case 5:return _archivoPedido.getNombre();
  case 6:return _archivoDetallePedido.getNombre();
  case 7:return _archivoPicking.getNombre();
  case 8:return _archivoDetallePicking.getNombre();
  case 9:return _archivoPaquete.getNombre();
  case 10:return _archivoDetallePaquete.getNombre();
  case 11:return _archivoChofer.getNombre();
  case 12:return _archivoVehiculo.getNombre();
  case 13:return _archivoEntrega.getNombre();
 }
 return "";
}
bool ConfiguracionManager::copiarArchivo(const char *origen, const char *destino) {
 FILE *entrada=fopen(origen,"rb");
 if(entrada==nullptr)return false;
 FILE *salida=fopen(destino,"wb");
 if(salida==nullptr){
  fclose(entrada);return false;
 }
 char bloque[4096];
 size_t leidos;
 bool ok=true;
 while((leidos=fread(bloque,1,sizeof(bloque),entrada))>0){
  if(fwrite(bloque,1,leidos,salida)!=leidos){
   ok=false;break;
  }
 }
 if(ferror(entrada))ok=false;
 if(fclose(salida)!=0)ok=false;
 fclose(entrada);
 return ok;
}
void ConfiguracionManager::copiar(bool restaurar) {
 cout<<"1 a 14: archivo individual; 15: todos\n";
 int num=pedirEntero("Seleccion: ");
 if(num<1||num>15)return;
 if(restaurar){
  int codigo=pedirEntero("Para confirmar restauracion ingrese 47839: ");
  if(codigo!=47839)return;
 }
 for(int i=0;i<14;i++){
  if(num==15||num==i+1){
   const char *nombre=nombreArchivo(i);
   char copia[120];
   snprintf(copia,sizeof(copia),"%s.bkp",nombre);
   bool ok=restaurar?
    copiarArchivo(copia,nombre):
    copiarArchivo(nombre,copia);
   cout<<nombre<<": "<<(ok?"OK":"ERROR")<<"\n";
  }
 }
}
void ConfiguracionManager::respaldar() {copiar(false);}
void ConfiguracionManager::restaurar() {copiar(true);}

void ConfiguracionManager::csvTexto(FILE *f, const char *s) {
 fputc('"',f);
 for(const char *p=s;*p;p++){
  if(*p=='"')fputc('"',f);
  fputc(*p,f);
 }
 fputc('"',f);
}
void ConfiguracionManager::csvFecha(FILE *f, const Fecha &d) {
 fprintf(f,"%02d/%02d/%04d",d.getDia(),d.getMes(),d.getAnio());
}
void ConfiguracionManager::csv(FILE *f, const Cliente &r) {
 fprintf(f,"%d,",r.getIdCliente());
 csvTexto(f,r.getRazonSocial());fputc(',',f);
 csvTexto(f,r.getCuit());fputc(',',f);
 csvTexto(f,r.getTelefono());fputc(',',f);
 csvTexto(f,r.getEmail());fputc(',',f);
 csvTexto(f,r.getDomicilio());
 fprintf(f,",%d\n",(int)r.getEliminado());
}
void ConfiguracionManager::csv(FILE *f, const Sucursal &r) {
 fprintf(f,"%d,",r.getIdSucursal());
 csvTexto(f,r.getNombre());fputc(',',f);
 csvTexto(f,r.getDireccion());fputc(',',f);
 csvTexto(f,r.getLocalidad());fputc(',',f);
 csvTexto(f,r.getProvincia());
 fprintf(f,",%d\n",(int)r.getEliminado());
}
void ConfiguracionManager::csv(FILE *f, const Producto &r) {
 fprintf(f,"%d,%d,%d,",r.getIdProducto(),r.getIdCliente(),r.getIdSucursal());
 csvTexto(f,r.getSku());fputc(',',f);
 csvTexto(f,r.getDescripcion());
 fprintf(f,",%d,",r.getStock());
 csvTexto(f,r.getUbicacion());
 fprintf(f,",%d,%d\n",r.getStockBloqueado(),(int)r.getEliminado());
}
void ConfiguracionManager::csv(FILE *f, const Recepcion &r) {
 fprintf(f,"%d,%d,%d,",r.getIdRecepcion(),r.getIdCliente(),r.getIdSucursal());
 csvFecha(f,r.getFecha());
 fprintf(f,",%d,%d\n",r.getEstado(),(int)r.getEliminado());
}
void ConfiguracionManager::csv(FILE *f, const DetalleRecepcion &r) {
 fprintf(f,"%d,%d,%d\n",r.getIdRecepcion(),r.getIdProducto(),r.getCantidad());
}
void ConfiguracionManager::csv(FILE *f, const Pedido &r) {
 fprintf(f,"%d,%d,%d,",r.getIdPedido(),r.getIdCliente(),r.getIdSucursal());
 csvFecha(f,r.getFecha());fputc(',',f);
 csvTexto(f,r.getNombreDestinatario());fputc(',',f);
 csvTexto(f,r.getDireccionDestinatario());fputc(',',f);
 csvTexto(f,r.getTelefonoDestinatario());
 fprintf(f,",%d,%d\n",r.getEstado(),(int)r.getEliminado());
}
void ConfiguracionManager::csv(FILE *f, const DetallePedido &r) {
 fprintf(f,"%d,%d,%d\n",r.getIdPedido(),r.getIdProducto(),r.getCantidad());
}
void ConfiguracionManager::csv(FILE *f, const Picking &r) {
 fprintf(f,"%d,%d,",r.getIdPicking(),r.getIdPedido());
 csvFecha(f,r.getFechaInicio());fputc(',',f);
 csvFecha(f,r.getFechaFin());
 fprintf(f,",%d\n",r.getEstado());
}
void ConfiguracionManager::csv(FILE *f, const DetallePicking &r) {
 fprintf(f,"%d,%d,%d\n",r.getIdPicking(),r.getIdProducto(),r.getCantidad());
}
void ConfiguracionManager::csv(FILE *f, const Paquete &r) {
 fprintf(f,"%d,%d,%d,%.2f,%d,%d\n",
  r.getIdPaquete(),r.getIdPedido(),r.getNumeroBulto(),
  (double)r.getPeso(),r.getEstado(),(int)r.getEliminado());
}
void ConfiguracionManager::csv(FILE *f, const DetallePaquete &r) {
 fprintf(f,"%d,%d,%d\n",r.getIdPaquete(),r.getIdProducto(),r.getCantidad());
}
void ConfiguracionManager::csv(FILE *f, const Chofer &r) {
 fprintf(f,"%d,%d,",r.getIdChofer(),r.getDni());
 csvTexto(f,r.getNombre());fputc(',',f);
 csvTexto(f,r.getApellido());fputc(',',f);
 csvTexto(f,r.getTelefono());
 fprintf(f,",%d\n",(int)r.getEliminado());
}
void ConfiguracionManager::csv(FILE *f, const Vehiculo &r) {
 fprintf(f,"%d,",r.getIdVehiculo());
 csvTexto(f,r.getPatente());fputc(',',f);
 csvTexto(f,r.getMarca());fputc(',',f);
 csvTexto(f,r.getModelo());
 fprintf(f,",%.2f,%d,%d\n",
  (double)r.getCapacidadCarga(),
  (int)r.getDisponible(),(int)r.getEliminado());
}
void ConfiguracionManager::csv(FILE *f, const Entrega &r) {
 fprintf(f,"%d,%d,%d,%d,",
  r.getIdEntrega(),r.getIdPaquete(),r.getIdChofer(),r.getIdVehiculo());
 csvFecha(f,r.getFecha());
 fprintf(f,",%d,",r.getEstado());
 csvTexto(f,r.getMotivo());
 fputc('\n',f);
}

void ConfiguracionManager::exportarCsv() {
 cout<<"1 a 14: archivo individual; 15: todos\n";
 int n=pedirEntero("Seleccion: ");
 if(n<1||n>15)return;
 for(int j=0;j<14;j++){
  if(n!=15&&n!=j+1)continue;
  char nombre[120];
  snprintf(nombre,sizeof(nombre),"%s.csv",nombreArchivo(j));
  FILE *f=fopen(nombre,"w");
  if(f==nullptr){
   cout<<"No se pudo abrir "<<nombre<<"\n";continue;
  }
  switch(j){
   case 0:{
    fprintf(f,"idCliente,razonSocial,cuit,telefono,email,domicilio,eliminado\n");
    Cliente r;
    for(int i=0;i<_archivoCliente.cantidad();i++)
     if(_archivoCliente.leer(i,r))csv(f,r);
    break;
   }
   case 1:{
    fprintf(f,"idSucursal,nombre,direccion,localidad,provincia,eliminado\n");
    Sucursal r;
    for(int i=0;i<_archivoSucursal.cantidad();i++)
     if(_archivoSucursal.leer(i,r))csv(f,r);
    break;
   }
   case 2:{
    fprintf(f,"idProducto,idCliente,idSucursal,sku,descripcion,stock,ubicacion,stockBloqueado,eliminado\n");
    Producto r;
    for(int i=0;i<_archivoProducto.cantidad();i++)
     if(_archivoProducto.leer(i,r))csv(f,r);
    break;
   }
   case 3:{
    fprintf(f,"idRecepcion,idCliente,idSucursal,fecha,estado,eliminado\n");
    Recepcion r;
    for(int i=0;i<_archivoRecepcion.cantidad();i++)
     if(_archivoRecepcion.leer(i,r))csv(f,r);
    break;
   }
   case 4:{
    fprintf(f,"idRecepcion,idProducto,cantidad\n");
    DetalleRecepcion r;
    for(int i=0;i<_archivoDetalleRecepcion.cantidad();i++)
     if(_archivoDetalleRecepcion.leer(i,r))csv(f,r);
    break;
   }
   case 5:{
    fprintf(f,"idPedido,idCliente,idSucursal,fecha,nombreDestinatario,direccionDestinatario,telefonoDestinatario,estado,eliminado\n");
    Pedido r;
    for(int i=0;i<_archivoPedido.cantidad();i++)
     if(_archivoPedido.leer(i,r))csv(f,r);
    break;
   }
   case 6:{
    fprintf(f,"idPedido,idProducto,cantidad\n");
    DetallePedido r;
    for(int i=0;i<_archivoDetallePedido.cantidad();i++)
     if(_archivoDetallePedido.leer(i,r))csv(f,r);
    break;
   }
   case 7:{
    fprintf(f,"idPicking,idPedido,fechaInicio,fechaFin,estado\n");
    Picking r;
    for(int i=0;i<_archivoPicking.cantidad();i++)
     if(_archivoPicking.leer(i,r))csv(f,r);
    break;
   }
   case 8:{
    fprintf(f,"idPicking,idProducto,cantidad\n");
    DetallePicking r;
    for(int i=0;i<_archivoDetallePicking.cantidad();i++)
     if(_archivoDetallePicking.leer(i,r))csv(f,r);
    break;
   }
   case 9:{
    fprintf(f,"idPaquete,idPedido,numeroBulto,peso,estado,eliminado\n");
    Paquete r;
    for(int i=0;i<_archivoPaquete.cantidad();i++)
     if(_archivoPaquete.leer(i,r))csv(f,r);
    break;
   }
   case 10:{
    fprintf(f,"idPaquete,idProducto,cantidad\n");
    DetallePaquete r;
    for(int i=0;i<_archivoDetallePaquete.cantidad();i++)
     if(_archivoDetallePaquete.leer(i,r))csv(f,r);
    break;
   }
   case 11:{
    fprintf(f,"idChofer,dni,nombre,apellido,telefono,eliminado\n");
    Chofer r;
    for(int i=0;i<_archivoChofer.cantidad();i++)
     if(_archivoChofer.leer(i,r))csv(f,r);
    break;
   }
   case 12:{
    fprintf(f,"idVehiculo,patente,marca,modelo,capacidadCarga,disponible,eliminado\n");
    Vehiculo r;
    for(int i=0;i<_archivoVehiculo.cantidad();i++)
     if(_archivoVehiculo.leer(i,r))csv(f,r);
    break;
   }
   case 13:{
    fprintf(f,"idEntrega,idPaquete,idChofer,idVehiculo,fecha,estado,motivo\n");
    Entrega r;
    for(int i=0;i<_archivoEntrega.cantidad();i++)
     if(_archivoEntrega.leer(i,r))csv(f,r);
    break;
   }
  }
  fclose(f);
  cout<<"Exportado "<<nombre<<"\n";
 }
}
