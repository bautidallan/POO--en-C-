/*
Una Agencia de vehículos de alquiler desea llevar control de los mismos y para ello
los ha clasificado de acuerdo a su tipo. Todos tienen licencia, nombre chofer, nombre
dueño, modelo (año patentamiento) y cantidad de pasajeros que están transportando.
Las características que los diferencian son:
 Los TAXIS cobran cada viaje $1630 por km recorrido más $2000 por la bajada de bandera.
 Los REMISES cobran $1650 por km recorrido y no cobran bajada de bandera.
 Las COMBIS agregan su capacidad y una lista dinámica con los DNI de los pasajeros que
transportan (está vacía si no está en viaje). Cobran el viaje así: por viajes de
▪ hasta 100km $20000 por persona si la combi transporta hasta un 50% de su capacidad y
$18000 por persona en cualquier otro caso.
▪ entre 100 y hasta 200km; $27000 por persona
▪ más de 200km; $350000 independientemente de la cantidad de pasajeros
Los autos de más de un año de antigüedad realizan descuentos. Del 10% si tienen más de 1
año y del 20% si tienen más de 4 años.
*/

#include <iostream>
#include <string.h>

using namespace std;

const int anioAc=2025;

typedef struct NODO{
    int dato;
    struct NODO *sig;
}NODO;

typedef NODO *Tlista;

class AutoGeneric{
    char licencia[10];
    char nomChofer[20];
    char duenio[20];
    int modelo;
    int cantPasajeros;
public:
    virtual void XX(int i)=0;
    int obtPasajeros(){ return cantPasajeros;}
    int obtAntiguedad(){return modelo;}
    AutoGeneric(char *l,char *n,char *d,int anio,int cp);
    virtual float costoTraslado(int cantKm);
    virtual void incializaLista();
    virtual void agregaPasajeros();
    virtual void Muestra();
    virtual int existeDni(int dniBuscado){return 0;};
};

class Taxi:public AutoGeneric{
public:
    float costoTraslado(int cantKm);
};

class Remis:public AutoGeneric{
public:
    float costoTraslado(int cantKm);
};

class Combi:public AutoGeneric{
    int capacidad;
    Tlista listaDni;
public:
      void XX(int x);
      Combi(int cap);
      float costoTraslado(int cantKm);
      void inicializaLista(){listaDni=NULL;}
      void agregaPasajeros(int DNI);
      void Muestra();
      int existeDni(int dniBuscado);
};

float Taxi::costoTraslado(int cantKm){
    float costo=2000;
    int antiguedad;
    costo=costo+(1630*cantKm);
    antiguedad=obtAntiguedad();
    if ((anioAc-antiguedad)>1 && (anioAc-antiguedad)<4){
        costo=costo*0.9;
    }
    else{
        if((anioAc-antiguedad)>4){
            costo=costo*0.8;
        }
    }
    return costo;
}

float Remis::costoTraslado(int cantKm){
    float costo=0;
    int antiguedad;
    costo=1600*cantKm;
    antiguedad=obtAntiguedad();
    if ((anioAc-antiguedad)>1 && (anioAc-antiguedad)<4){
        costo=costo*0.9;
    }
    else{
        if((anioAc-antiguedad)>4){
            costo=costo*0.8;
        }
    }
    return costo;
}
float Combi::costoTraslado(int cantKm){
    float costo=0;
    int antiguedad;
    if(cantKm<100){
        if(obtPasajeros()<=(capacidad/50)){
            costo=2000*obtPasajeros();
        }
        else{
            costo=18000*obtPasajeros();
        }
    }
    else{
        if(cantKm<200){
            costo=obtPasajeros()*27000;
        }
        else{
            costo=350000;
        }
    }
    antiguedad=obtAntiguedad();
    if ((anioAc-antiguedad)>1 && (anioAc-antiguedad)<4){
        costo=costo*0.9;
    }
    else{
        if((anioAc-antiguedad)>4){
            costo=costo*0.8;
        }
    }
    return costo;
}
void AutoGeneric::Muestra(){
    cout<<licencia<<nomChofer<<duenio<<modelo<<cantPasajeros<<endl;
}

void Combi::Muestra(){
    AutoGeneric::Muestra();
    cout<< capacidad;

}

int Combi::existeDni(int dniBuscado){
    Tlista act;
    act=listaDni;
    while(act!=NULL && act->dato!=dniBuscado){
        act=act->sig;
    }
    if (act!=NULL){
        return 1;
    }
    else{
        return 0;
    }
}

class Agencia{
    AutoGeneric *listaAutos[100];
    public:
    void muestraViaje(char *lic,int km,int cantp);
    int BuscaLic(char *lic);
    void recibeDni(int dni);
};

void Agencia::muestraViaje(char *lic,int km,int cantp){
    int pos;
    float costo;
    pos=BuscaLic(lic);
    if (pos!=-1){
        listaAutos[pos]->Muestra();
        cout<<listaAutos[pos]->costoTraslado(km)<<endl;
    }
    else{
        cout<<"La licencia en busca no existe"<<endl;
    }
}

void Agencia::recibeDni(int dni){
    int i=0; int cumple=0;
    while(i<1000 && !cumple){
        cumple=listaAutos[i]->existeDni(dni);
        i++;
    }
    if(cumple){
        cout<<"La persona con el DNI solicitado esta en vaije !"<<endl;
    }
}

int main(){
    AutoGeneric *p;
    p=new Combi(30);
    p->incializaLista();

}