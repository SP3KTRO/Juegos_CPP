//Clase boton
class boton
{
	public:
	//Variables
	int xi,xf,yi,yf;
	//Metodos
	void posicion(int, int, int, int);	
	int prueba(void);
	int prueba(char *);
	void estado(char *, int, int, int, int);
	void estado(char *, char *);
	void estado(char *);
};
//Metodos de la clase
void boton::posicion(int a, int b, int c, int d)
{
	xi=a; xf=c; yi=b; yf=d;
}
int boton::prueba(void)
{
	if(mousex()>xi&&mousex()<xf&&mousey()>yi&&mousey()<yf&&ismouseclick(WM_LBUTTONDOWN))
	{
		clearmouseclick(WM_LBUTTONDOWN);
		return 1;
	}
	else
	{
	return 0;
	}
}
int boton::prueba(char *nom)
{
	if(mousex()>xi&&mousex()<xf&&mousey()>yi&&mousey()<yf&&ismouseclick(WM_LBUTTONDOWN))
	{
		clearmouseclick(WM_LBUTTONDOWN);
		readimagefile(nom,xi,yi,xf,yf);
		return 1;
	}
	else
	{
		return 0;
	}
}
void boton::estado(char *nom, int x1, int y1, int x2, int y2)
{
	if(mousex()>xi&&mousex()<xf&&mousey()>yi&&mousey()<xf)
	{
		readimagefile(nom,x1,y1,x1+x2,y1+y2);
	}
}
void boton::estado(char *nom, char *nom2)
{
	if(mousex()>xi&&mousex()<xf&&mousey()>yi&&mousey()<xf)
	{
		readimagefile(nom,xi,yi,xf,yf);
	}
	else
	{
		readimagefile(nom2,xi,yi,xf,yf);
	}
}	
void boton::estado(char *nom)
{
	readimagefile(nom,xi,yi,xf,yf);
}	
