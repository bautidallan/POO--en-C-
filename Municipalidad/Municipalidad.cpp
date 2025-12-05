/*
La Municipalidad ha efectuado un relevamiento con el fin de agilizar el cobro del
impuesto inmobiliario (que es trimestral), dando origen a la siguiente jerarquía de clases:
CLASE BASE : PROPIEDAD
Atributos : Código (ANU10); Superficie; DatosPropietario; Zona (0 a 9); ListaTrimestresAdeudados (*)
CalculaDeuda : devuelve el importe adeudado.
CancelaDeuda : recibe una cantidad C y cancela los C trimestres más recientes
CalculaImpuesto : devuelve el valor del impuesto inmobiliario.
Los que considere necesarios para una correcta implementación.
(*) Es dinámica, en cada nodo se registra el trimestre (1 a 4) y el año, y está ordenada de forma
descendente por año/trimestre. Puede estar vacía.
SUBCLASE : CASA (de PROPIEDAD)
Agrega:
Atributos : SupCubierta; Tipo (1:Chalet; 2:PH); Año (de la construcción)
Métodos : Los que considere necesarios para una correcta implementación.
SUBCLASE : COMERCIO (de PROPIEDAD)
Agrega:
Atributos : Rubro (1 a 5); Habilitación ([P]rovisoria o [D]efinitiva)
Métodos : Los que considere necesarios para una correcta implementación.
 Se cuenta con una Tabla de 10 elementos que contiene el valor del impuesto por m2
. Zona es el índice.
 La función CalculaImpuesto se define para:
 Propiedad: la superficie por el valor del impuesto en la zona.
 Casa: [la superficie más el 50% de la superficie cubierta] por el valor del impuesto en la zona. Si es PH
se bonifica con un descuento según la antigüedad:
 del 10% si tiene hasta 10 años de antigüedad
 del 15% en otro caso
 Comercio:
 Rubro de 1 a 3: [la superficie por el valor del impuesto en la zona] por 1.1
 Rubro de 4 a 5: [la superficie por el valor del impuesto en la zona] por 1.25 si la Habilitación es
provisoria; o por 1.30 si la Habilitación es definitiva.
CLASE : TESORERIA
Atributos : Lista de Propiedades (si lo considera conveniente, puede suponer no más de 1000).
Métodos : Ingreso y eliminación de Propiedades. Pago de Impuestos adeudados. Inserción de
nuevas deudas. Listados. Otros.
*/

#include <iostream>
#include <string.h>

using namespace std;

const int VALORES_IMPUESTOS[10]={1290,3000,5670,4569,2100,4350,9000,8600,7000,12000};
const int anioActual=2025;

typedef struct NODO{
    int trim;
    int anio;
    struct NODO *sig;
}NODO;

typedef NODO *Tlista;



class Propiedad{
    char codigo[10];
    float superficie;
    char datosProp[20];
    int zona;// 1 a 9
    Tlista trimestresAdeu;
    public:
    Tlista devuelveList(){return trimestresAdeu;}
    char *obtCod(){return codigo;}
    int obtZona(){return zona;}
    float obtSuper(){return superficie;}
    float calculaDeuda();
    void cancelaDeuda(int cant);
    virtual void muestra(){cout <<codigo<<superficie<<datosProp<<zona<<endl;}
    virtual float calculaImpuesto();
    virtual float devuelveCubierta()=0;
    virtual char estaHabilitado();
    virtual int obtRubro();
    ~Propiedad(){
        Tlista aux;
        while(trimestresAdeu!=NULL){
            aux=trimestresAdeu;
            trimestresAdeu=trimestresAdeu->sig;
            free(aux);
        }
    }
};

class Casa:public Propiedad{
    float supCubierta;
    int tipo; //1 =chalet o 2= PH
    int anioConstruido;
    public:
    float calculaImpuesto();
    float devuelveCubierta(){return supCubierta;}
};

class Comercio:public Propiedad{
    int rubro; // 1 a 5
    char habilitacion; // P provisoria o D definitiva;
    public:
    float calculaImpuesto();
    char estaHabilitado(){return habilitacion;}
    int obtRubro(){return rubro;}
};

float Propiedad::calculaImpuesto(){
    return superficie*VALORES_IMPUESTOS[zona];
}
float Casa::calculaImpuesto(){
    float costo,sumaSuperficies;
    sumaSuperficies=obtSuper()+(supCubierta/2);
    costo=sumaSuperficies*VALORES_IMPUESTOS[obtZona()];
    if(tipo==2){
        if(anioActual-anioConstruido<10){
            costo=costo*0.9;
        }
        else{
            costo=costo*0.85;
        }
    }
    return costo;
}

float Comercio::calculaImpuesto(){
    float costo;
    costo=costo=(obtSuper()*VALORES_IMPUESTOS[obtZona()]);
    if(rubro>1 && rubro <3){
        costo=costo*1.1;
    }
    else{
        if (habilitacion=='P'){
            costo=costo*1.25;
        }
        else{
            costo=costo*1.30;
        }
    }
    return costo;
}

typedef struct NODOP{
    Propiedad *prop;
    struct NODOP *sig;
}NODOP;

typedef NODOP *TlistaP;

// TotRecauda  recibe Z, T y A; calcula y devuelve lo que se adeuda en el trimestre T del año A en la zona Z.

class Tesoreria{
    TlistaP listaProp;
    public:
    void IngresaPropiedad();
    void Eliminapropiedad();
    void PagarDeuda();
    float totRecauda(int t,int anio, int zona);
    float pagaUno(char codigo[10],float dinero);
    void esMoroso(char cod[10]);
};

float Tesoreria::totRecauda(int t, int anio, int zona){
    float total=0;
    TlistaP act;
    Tlista trimestresPropAct;
    act=listaProp;
    while (act!=NULL){
        if(act->prop->obtZona()==zona){
            trimestresPropAct=act->prop->devuelveList();
            while(trimestresPropAct!=NULL){
                if(t=trimestresPropAct->trim){
                    if(anio=trimestresPropAct->anio){
                        total+=act->prop->calculaImpuesto();
                    }
                }
                trimestresPropAct=trimestresPropAct->sig;
            }
        }   
        act=act->sig;
    }
    return total;
}
/*PagaUno recibe C y Din; cancela la máxima cantidad posible de trimestres adeudados de la propiedad 
con código C con Din pesos, y retorna en Din el excedente.
*/
float Tesoreria::pagaUno(char codigo[10],float dinero){

}

/*
 EsMoroso? - A partir de un Codigo, busca la propiedad con dicho Código; muestra los
datos de la misma, informa si o no moroso y devuelve el importe adeudado.
*/

void Tesoreria::esMoroso(char cod[10]){
    TlistaP act;
    float deuda=0;
    act=listaProp;
    while (act!=NULL && strcmp(act->prop->obtCod(),cod)!=0){
        act=act->sig;
    }
    if(act!=NULL){
        act->prop->muestra();
        if(act->prop->devuelveList()!=NULL){
            deuda=act->prop->calculaDeuda();
            cout<<"Es moroso y su deuda es "<<deuda<<endl;
        }
    }

}

