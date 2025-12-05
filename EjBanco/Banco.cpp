/*
20. Sea la siguiente jerarquía de clases que representa el manejo de las cuentas en
una sucursal de algún Banco:
CLASE BASE: CUENTA (abstracta)
Atributos: CODCLIENTE, NROCUENTA, FECHAAPERTURA, SALDO, MOVIMIENTOS (máximo
últimos 20: tipo, monto, fecha), INTERES
Métodos: cierre, depósito (puede ser cheque o efectivo), extracción, resumen, descuentos
por gastos (una vez al mes $20000) y los que considere necesarios.
SUBCLASE: AHORRO (de CUENTA)
Agrega: Atributos: CANT EXTRACCIONES (máxima permitida), DEPOSITA CHEQUE (S/N)
Métodos: para el mantenimiento de los atributos, y la autorización o no para depositar
cheques.
(Una Cuenta de Ahorro no tiene descubierto permitido)
SUBCLASE: CORRIENTE (de CUENTA)
Agrega: Atributos: MONTO DESCUBIERTO MAXIMO
Métodos: para el mantenimiento de los atributos, y el cierre por descubierto superior al
permitido.
CLASE: BANCO
Atributos: LISTA de CUENTAS (puede suponerse que no excederán las 1000 y ordenada por
Número de Cuenta), LISTA de CLIENTES (puede suponerse que no excederán los 500 y
ordenada por Código de Cliente y además de este dato contiene otro como DNI, teléfono, etc) y
otros (de ser necesario)
Métodos: apertura y cierre de nuevas cuentas, resumen de cuentas, depósitos y extracciones
en las cuentas, listados, ingreso y egreso de clientes.
Se pide:
a. Definir las clases (atributos y cabeceras de los métodos) descriptas y para el
Banco que las controla.
b. Desarrollar el método Extraer() de Banco que recibe un NroCuenta y un monto y
debe informar si la extracción pudo concretarse y el saldo actual de la cuenta.
c. Desarrollar el método ListadoporSaldo() de Banco que debe mostrar todos los
datos (incluidos los datos del titular) de aquellas cuentas que tengan saldo deudor.
d. Desarrollar el método Elimina() de Banco que dado un NroCuenta lo dé de baja de
la lista. Si dicha cuenta era la única del cliente, informar la situación.
e. Desarrollar todos los métodos que se hayan invocado en b.-
, c.- y d.-
*/



#include <iostream>
#include <string>
using namespace std;

class Movimientos{
    char tipo;
    float monto;
    char fecha[10];
public:
    Movimientos(char t,float montoMov,char *fechaMov){
        tipo=t;
        monto=montoMov;
        strcpy(fecha,fechaMov);
    }
};

class Cuenta{
    int codCliente;
    int nroCuenta;
    char fechaAp[10];
    float saldo;
    Movimientos *arrayMovs[20];
    float interes;
    public:
     Cuenta(int cod,int nro, char *fechaAc,float saldoIn);
     void deposito(char t);
     void cierre();
     void realizarExtraccion(float cantidad);
     void resumen();
     void descuentos();
     int obtNumeroCuenta(){return nroCuenta;}
     float devuelveSaldo(){ return saldo;}
     virtual void XX(int i)=0; //Hace abstracta a la clase 
     void generaMov();
};

class Ahorro:public Cuenta{
    int cantExtracciones;
    char depoCheq;
    public:

};

class Corriente:public Cuenta{
    float montoDescubiert;
};
class Cliente{
    int codigo;
    int dni;
    int telefono;
public:
    void muestra(){cout <<codigo<<dni<<telefono<<endl;}
};

class Banco{
   Cuenta *listaCuentas[1000];    
   Cliente *listaCliente[500];
   void agregaCliente();
   void agregaCuenta();  
   void resumenCuentas();
   void deposito();
   float extraccion();
   void mostrarClientes();
   void cerrarCuenta();
   void Extraer(int nCuenta,float monto);
   int buscaCuenta(int nc);
   void ListarDeudores();
   void Elimina(int idCuenta);
   int buscaClient(int cuenta);
};

void Cuenta::realizarExtraccion(float cantidad){
    if((saldo-cantidad)>=0){
        saldo=saldo-cantidad;
    }
    else{
        cout<<'No es posible realizar la extraccion'<<endl;
    }
}
int Banco:: buscaCuenta(int nc){
    int i=0;
    while (i<1000 && nc<listaCuentas[i]->obtNumeroCuenta()){
        i++;
    }
    if(nc==listaCuentas[i]->obtNumeroCuenta()){
        return i;
    }
    else{ return -1;}

}
void Banco::Extraer(int nCuenta, float monto){
    int pos;float saldoAc;
    pos=buscaCuenta(nCuenta);
    if (pos!=-1){
        listaCuentas[pos]->realizarExtraccion(monto);
        cout<<"El estado de saldo actual de la cuenta es "<<listaCuentas[pos]->devuelveSaldo()<<endl;
    }
    else{
        cout<<"La cuenta buscada no existe"<<endl;
    }
}
void Banco::Elimina(int idCuenta){
    int pos,j=0;
}