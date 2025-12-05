#include <iostream>
#include <string.h>
using namespace std;

class PERSONA {
int edad;
char nya [25];
public:
     PERSONA(int edad,char *n);
    void muestra() {cout << " "<<edad<<" " << nya<<endl;}
    void Pone_Nom(char *cad){strcpy(nya,cad);}
    ~PERSONA(){cout<<"Me fui"<<endl;}
};
class PROFESOR:public PERSONA {
int CantMaterias;
char nom [20], ape[20];
public:
     PROFESOR(int ed,char *na,int cm,char *n,char *ap);
    void muestra(){PERSONA::muestra();cout <<nom << ape << CantMaterias<<endl;};
    void Pone_Mate(int m){CantMaterias = m;}
};
class ALUMNO:public PERSONA {
int Matricula;
char carrera [20];
public:
    ALUMNO();
    void muestra(){muestra();}
};

PERSONA::PERSONA(int e, char *n){
    edad=e;
    strcpy(nya,n);
}
PROFESOR ::PROFESOR(int ed,char *na,int cm,char *n,char *ap):PERSONA(ed,na){
    CantMaterias=cm;
    strcpy(nom,n);
    strcpy(ape,ap);
}

int main(){
    PERSONA *ptr;
    ptr=new PERSONA(23,"Bauti dallan");
    ptr->muestra();
    delete ptr;
    ptr=new PROFESOR(67,"Jorgito",3,"Jorge","Biarriz");
    ptr->muestra();
    cout<<"Estoy en C++"<<endl;
    return 0;
}
