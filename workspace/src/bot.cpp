#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "DatosMemCompartida.h"
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(int argc,char* argv[])
{
	int i;
	DatosMemCompartida* dat;
	char *direccion;
	int fd;
	
	fd=open("memoria_compartida_tenis", O_RDWR);
	if (fd == -1)
	{
		perror("Error al abrir el archivo"); 
		return 1;
	}
	direccion=(char*)mmap(NULL, sizeof(DatosMemCompartida), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (direccion == MAP_FAILED)
	{
		perror("Error en la proyeccion mmap"); 
		return 1;
	}
	close(fd);
	dat=(DatosMemCompartida*)direccion;

	while(1)
	{
		usleep(25000);
		
		float centro_raqueta = (dat->raqueta1.y1 + dat->raqueta1.y2)/2.0f;
		
		if (dat->esfera.centro.x < 0) // Solo reacciona si está cerca
		{
		if (centro_raqueta < dat->esfera.centro.y)
		dat->accion = 1;
		else if (centro_raqueta > dat->esfera.centro.y)
		dat->accion = -1;
		}
		//else dat->accion = 0;  // Para esto habría que implementar OnKeyboardUp para detener las acciones de las teclas
		
		if (dat->accion == -99) {
                munmap(dat, sizeof(DatosMemCompartida));
                exit(0);
	        }       
	}
	
	return 0;
}
