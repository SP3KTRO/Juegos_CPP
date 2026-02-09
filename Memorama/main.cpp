#include <time.h>
#include <graphics.h>
#include "boton.h"

char *p[16]={"imagenes\\imagen0.jpg",
             "imagenes\\imagen1.jpg",
             "imagenes\\imagen2.jpg",
             "imagenes\\imagen3.jpg",
             "imagenes\\imagen4.jpg",
             "imagenes\\imagen5.jpg",
             "imagenes\\imagen6.jpg",
             "imagenes\\imagen7.jpg",
             "imagenes\\imagen8.jpg",
             "imagenes\\imagen9.jpg",
             "imagenes\\imagen10.jpg",
             "imagenes\\imagen11.jpg",
             "imagenes\\imagen12.jpg",
             "imagenes\\imagen13.jpg",
             "imagenes\\imagen14.jpg",
             "imagenes\\imagen15.jpg"};
//Clase carta           
class carta: public boton
{
	private:
	int id;
	bool bandera;
	public:
	carta(void);
	int mostrar(void);	
	void asignar(int);	
	void probar(int);	
	void cargarImagen(void);
	int voltear(void);	
};
//Prototipos
void generar(carta *);
int leer(carta *);
int invertir(carta *);
void buscar(carta *,int);
//Constructor
carta::carta(void)
{
	id=0;
	bandera=0;
}
//Metodos de la clase
int carta::mostrar(void)
{
	return id;
}
void carta::asignar(int d)
{
	id=d;
}
void carta::probar(int d)
{
	if(d==id)
	{
		bandera=0;
	}
}
void carta::cargarImagen(void)
{
	if(bandera!=1)
	{
		estado(p[0]);
	}
}
int carta::voltear(void)
{
	if(bandera!=1&&prueba(p[id]))
	{
		bandera=1;
		return id;
	}
	else
	{
		return 0;	
	}
}
//Definicion de prototipos
void generar(carta *c)
{
	int v,b;
	for (int i=0;i<30;)
	{
		v=1+rand()%30; b=1;
		for (int j=0;j<30;j++)
	  	{
			if(v==c[j].mostrar())
			{
				b=0;break;
			}
		}
		if(b)
		{
			b=1;
			c[i].asignar(v);
			i++;
		}
	}
	for (int i=0;i<30;i++)
	{
		if(c[i].mostrar()>15)
		{
			c[i].asignar(c[i].mostrar()-15);
		}
	}
}
int leer(carta *c)
{
	int a;
	while(true)
	{
		for(int i=0;i<30;i++)
		{
			a=c[i].voltear();
			if (a!=0)
		    {
				return a;
			}
		}
	}
}
int invertir(carta *c)
{
	for(int i=0;i<30;i++)
	{
		c[i].cargarImagen();
	}
}
void buscar(carta *c, int p)
{
	for(int i=0;i<30;i++)
	{
		c[i].probar(p);
	}
}
//Main
int main()
{
	srand(time(NULL));
	int a,b;
	int cont=0;
	initwindow(500,500,"Memorama",200,100);
	FreeConsole();
	    carta c[6][5];
	    generar(c[0]);	    
	    for(int t=0,x=10;t<6;t++,x+=75)
	    {
			for(int p=0,y=10;p<5;p++,y+=95)
	    	{
	       		c[t][p].posicion(x,y,x+70,y+90);
	       		c[t][p].cargarImagen();
		   	}
		}
    while(true)
    {
    	a=leer(c[0]);
    	b=leer(c[0]);
    	if (a-b==0)
		{
			cont++;
		}
		else
		{
			buscar(c[0],a);
			buscar(c[0],b);
		}
		Sleep(400);
		invertir(c[0]);
	}	
	getch();
	return EXIT_SUCCESS;
}
