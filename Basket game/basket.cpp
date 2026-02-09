//Presentado por Jorge Daniel Callejas
//20212578014
#include <graphics.h>
#include <time.h>
#include <stdio.h>
#include <iostream>
using namespace std;

//Prototipos
int puntos=0;
bool vidas=true;
class Poste;
void Empezar();
class Jugador;
//Clase Bola
class Bola
{
	int bolax, bolay;
	public:
    Bola();
    void intro();
	void crearBola();
	void salto();
	friend bool proceso(Bola,Poste);
};
//Metodos clase Bola
Bola::Bola()
{
    bolax=100;
    bolay=300;
}
void Bola::intro ()
{
	settextstyle(3,0,8);
	setcolor(RED);
	outtextxy(150,100,"Juego de Basket");
	
	setfillstyle(2,LIGHTGREEN);
	bar(0,200,700,240);
	Sleep(2);
	
	settextstyle(5,0,5);
	setcolor(WHITE);
	outtextxy(100,400,"Presentado por Daniel Callejas");
	delay(800);
	
	settextstyle(6,0,4);
	setcolor(YELLOW);
	outtextxy(100,500,"Presione una tecla para continuar...");
	delay(100);
	getch();
	cleardevice();
	
	settextstyle(6,0,4);
	setcolor(YELLOW);
	outtextxy(250,50,"Instrucciones:");
	outtextxy(50,150,"Use la barra espaciadora para");
	outtextxy(50,200,"hacer saltar la pelota evitando");
	outtextxy(50,250,"tocar los postes y asi sumar");
	outtextxy(50,300,"puntos");
	delay(1000);
	
	setcolor(WHITE);
	outtextxy(50,500,"Presione una tecla para continuar...");
	getch();
}
void Bola::crearBola()
{
    setcolor(COLOR(245,107,5));
	circle(bolax,bolay,30);
	setfillstyle(SOLID_FILL,COLOR(245,107,5));
    floodfill(bolax,bolay,COLOR(245,107,5));

    setcolor(BLACK);
	line(bolax+30,bolay,bolax-30,bolay);
    line(bolax,bolay+30,bolax,bolay-30);
	line(bolax+15,bolay+25,bolax-15,bolay-25);
    line(bolax+25,bolay+15,bolax-25,bolay-15);
	line(bolax-15,bolay+25,bolax+15,bolay-25);
    line(bolax-25,bolay+15,bolax+25,bolay-15);
    setfillstyle(SOLID_FILL,BLACK);
    floodfill(bolax,bolay,BLACK);
	bolay=bolay+7;
}
void Bola::salto()
{
    int a;
	if(kbhit())  //kbhit retorna 0 si no se ha registrado una pulsada de tecla
    {
		a=getch();
        if(bolay>30)
        {
        	bolay-=35;  //Altura del salto
		}	
    }
    if(bolay>getmaxy()) 
	{
		bolay=getmaxy()/2; //Si la pelota se cae, llega a la mitad
	}
}
//Clase Poste
class Poste
{
    int tam;
    int postex, postey;
    int hueco;
	public:
    Poste();
    void generarPostexy();
    void crearPoste();
    friend bool proceso(Bola,Poste);
};
//Metodos clase Poste
Poste::Poste()
{
    tam=50;
    postex=400;
	postey=300;
    hueco=75;
}
void Poste::generarPostexy()
{
    srand(time(0));
    postex=rand()%getmaxx()+300; //Crea los postes aleatorios
    srand(time(0));
    postey=rand()%150+100;
}
void Poste::crearPoste()
{
	setcolor(DARKGRAY);
    rectangle(postex,0,postex+tam,postey);
    setfillstyle(SOLID_FILL,DARKGRAY);
    floodfill(postex+3,postey-2,DARKGRAY);
    rectangle(postex,postey+hueco,postex+tam,postey+getmaxy());
    floodfill(postex+3,postey+hueco+3,DARKGRAY);
    postex=postex-18;
    if(postex<0)
    {
    	generarPostexy();
	} 
}
//Clase Jugador
class Jugador
{
	public:
    void verPuntos();
    void puntuar();
    friend bool proceso(Bola,Poste);
};
//Metodos clase Jugador
void Jugador::verPuntos()
{
    char cad[100];
    settextstyle(10,0,4);
	setcolor(BLACK);
	sprintf(cad,"Puntos: %d",puntos);
    outtextxy(500,10,cad);
}
void Jugador::puntuar()
{
	puntos=puntos+5;
}
//Definición friend Booleno
bool proceso(Bola bb,Poste pp) 
{
    char ch;
	if(bb.bolax>=pp.postex+5&&bb.bolax<=pp.postex+pp.tam)
    {
   		if(bb.bolay<pp.postey+5||bb.bolay>pp.postey+pp.hueco)
    	{
        	settextstyle(3, 0, 3);
			setcolor(RED);
			outtextxy(pp.postex,pp.postey+10,"Fin del Juego");
        	getch();
        	cleardevice();
        
			char cad[100];     
			settextstyle(10,0,5);
			setcolor(MAGENTA);
			sprintf(cad,"Total de puntos = %d",puntos);
			outtextxy(150,100,cad);
		
			settextstyle(10, 0, 4);
        	setcolor(BLACK);
			outtextxy(150,300,"Seleccione:");
			outtextxy(150,350,"'R' = Volver a jugar");
			outtextxy(150,400,"'ESC' = Salir");
        	ch=getch();
        	if(ch=='r')
        	{
            	vidas=true;
            	Empezar();
        	}
        	else
            {
            	vidas=false;
			}
        }
        else
		{
            return true;
        }
        return false;
	}
}
//Definición método empezar
void Empezar()
{
    Bola B;
    Poste P;  //Declaracion de objetos
    Jugador J;
	
	int gdriver=DETECT,gmode;
	initgraph(&gdriver,&gmode,"");
    initwindow(800,600,"Basket",300,30);
    B.intro();
	setbkcolor(LIGHTCYAN);
    cleardevice();
    
	while(vidas==true)
    {
		J.verPuntos();
       	P.crearPoste();
       	B.crearBola();
       	B.salto();
       	if(proceso(B,P))
       	{
    		J.puntuar();
       	}
        delay(90);
    	cleardevice();
    }
    getch();
    closegraph();
}
//Main
int main()
{
  Empezar();
  return 0;
}



