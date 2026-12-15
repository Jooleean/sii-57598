// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoCliente.h"
#include "glut.h"

#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

#define TUBO "tuberia_teclas"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMundo::CMundo()
{
	Init();
}

CMundo::~CMundo()
{
       // close(fd_tuberia);
       // close(fd_tuberia_teclas);
        unlink(TUBO);
}

void CMundo::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 800/600.0f, 0.1, 150);
}

void print(char *mensaje, int x, int y, float r, float g, float b)
{
	glDisable (GL_LIGHTING);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT) );

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColor3f(r,g,b);
	glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT)-18-y, 0);
	int len = strlen (mensaje );
	for (int i = 0; i < len; i++) 
		glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, mensaje[i] );
		
	glMatrixMode(GL_TEXTURE);
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable( GL_DEPTH_TEST );
}
void CMundo::OnDraw()
{
	//Borrado de la pantalla	
   	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Para definir el punto de vista
	glMatrixMode(GL_MODELVIEW);	
	glLoadIdentity();
	
	gluLookAt(0.0, 0, 17,  // posicion del ojo
		0.0, 0.0, 0.0,      // hacia que punto mira  (0,0,0) 
		0.0, 1.0, 0.0);      // definimos hacia arriba (eje Y)    

	/////////////////
	///////////
	//		AQUI EMPIEZA MI DIBUJO
	char cad[100];
	sprintf(cad,"Jugador1: %d",puntos1);
	print(cad,10,0,1,1,1);
	sprintf(cad,"Jugador2: %d",puntos2);
	print(cad,650,0,1,1,1);
	int i;
	for(i=0;i<paredes.size();i++)
		paredes[i].Dibuja();

	fondo_izq.Dibuja();
	fondo_dcho.Dibuja();
	jugador1.Dibuja();
	jugador2.Dibuja();
	esfera.Dibuja();

	/////////////////
	///////////
	//		AQUI TERMINA MI DIBUJO
	////////////////////////////

	//Al final, cambiar el buffer
	glutSwapBuffers();
}

void CMundo::OnTimer(int value)
{	

char cad[200];
int n = socket_servidor.Receive(cad, 200);

if (n > 0) // Si recibe
{
    sscanf(cad,"%f %f %f %f %f %f %f %f %f %f %d %d", &esfera.centro.x,&esfera.centro.y, &jugador1.x1,&jugador1.y1,&jugador1.x2,&jugador1.y2, &jugador2.x1,&jugador2.y1,&jugador2.x2,&jugador2.y2, &puntos1, &puntos2); 
}
else // n = 0 es EOF (fin de conexión), n <= 0 es error de red
{
   dat->accion = -99;
   munmap(dat, sizeof(DatosMemCompartida));
   socket_servidor.Close();
   exit(0);
}

	if (puntos1 > 2 || puntos2 > 2) // comprueba si un jugador llega a 3 puntos
	{
	        // unlink(TUBO);
	        dat->accion = -99;
	        munmap(dat, sizeof(DatosMemCompartida));
                socket_servidor.Close();
		exit(0);
	}
    
// Mandar datos a bot
        dat->esfera.centro.x = esfera.centro.x;
        dat->esfera.centro.y = esfera.centro.y;
        
        dat->raqueta1.y1 = jugador1.y1;
        dat->raqueta1.y2 = jugador1.y2;
        
if (dat->accion == 1) { char k = 'w'; socket_servidor.Send(&k, 1);}
if (dat->accion == -1) { char k = 's'; socket_servidor.Send(&k, 1); }


}

void CMundo::OnKeyboardDown(unsigned char key, int x, int y)
{
	
    socket_servidor.Send((char*)&key, 1);

/*switch(key)
	{
//	case 'a':jugador1.velocidad.x=-1;break;
//	case 'd':jugador1.velocidad.x=1;break;
	case 's':jugador1.velocidad.y=-4;break;
	case 'w':jugador1.velocidad.y=4;break;
	case 'l':jugador2.velocidad.y=-4;break;
	case 'o':jugador2.velocidad.y=4;break;

	}
	*/
}

void CMundo::Init()
{        

puntos1 = 0; puntos2 = 0;

fd_memoria_compartida = open("memoria_compartida_tenis", O_CREAT | O_RDWR, 0644);
ftruncate(fd_memoria_compartida, sizeof(DatosMemCompartida));
void* direccion_memoria = mmap(NULL, sizeof(DatosMemCompartida), PROT_READ | PROT_WRITE, MAP_SHARED, fd_memoria_compartida, 0);

close(fd_memoria_compartida);
dat = (DatosMemCompartida*)direccion_memoria;
dat->accion = 0;

char nombre[100];
std::cout << "Introduce tu nombre: ";
std::cin >> nombre;

char ip[] = "127.0.0.1";
socket_servidor.Connect(ip, 5000); // Misma IP y puerto que el servidor
socket_servidor.Send(nombre, strlen(nombre) + 1);

	Plano p;
// Pared inferior
// La asignación de color y vértices sería más compacta desde constructor o con estructura color = r,g,b
        p.r=0.4; p.g=0.1; p.b=0.4;
	p.x1=-7;p.y1=-5;
	p.x2=7;p.y2=-5;
	paredes.push_back(p);

// Pared superior
        p.r=0.4; p.g=0.1; p.b=0.4;
	p.x1=-7;p.y1=5;
	p.x2=7;p.y2=5;
	paredes.push_back(p);

	fondo_izq.r=0.7; fondo_izq.g=0.1; fondo_izq.b=0.7;
	fondo_izq.x1=-7;fondo_izq.y1=-5;
	fondo_izq.x2=-7;fondo_izq.y2=5;

	fondo_dcho.r=0.7; fondo_dcho.g=0.1; fondo_dcho.b=0.7;
	fondo_dcho.x1=7;fondo_dcho.y1=-5;
	fondo_dcho.x2=7;fondo_dcho.y2=5;

	//a la izq
	jugador1.r=0.2; jugador1.g=0.1; jugador1.b=0.8;
	jugador1.x1=-6;jugador1.y1=-1;
	jugador1.x2=-6;jugador1.y2=1;

	//a la dcha
	jugador2.r=0.8; jugador2.g=0.1; jugador2.b=0.2;
	jugador2.x1=6;jugador2.y1=-1;
	jugador2.x2=6;jugador2.y2=1;
}
