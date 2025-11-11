/*****************************************************
- PONTIFICIA UNIVERSIDAD JAVERIANA
- 
- Materia: Sistemas Operativos
- Docente: J. Corredor, PhD
- Autor: Juan Pablo Sanchez
- Programa: ficherosLab01.c
- Fecha: 2025-11-11
- Tema: Información detallada de ficheros y directorios
- -----
- Descripcion:
- Programa que recibe un nombre de directorio y muestra los nombres
- de ficheros y sus tamaños
*****************************************************/

#include <stdio.h> //librerias necesarias para que el codigo compile y corra correctamente
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
    DIR *d;  
    char nomdir[90], nomfich[90];  
    struct stat datos;  
    struct dirent *direc;  

    // Pide al usuario el nombre del directorio
    printf("Introduzca el Nombre de un Directorio: ");
    fgets(nomdir, sizeof(nomdir), stdin);
    nomdir[strlen(nomdir)-1] = '\0'; // Quita el salto de línea

    // Intenta abrir el directorio
    if ((d = opendir(nomdir)) == NULL) {
        printf("El directorio no existe\n");
        return -1;
    }

    // Lee cada entrada del directorio
    while ((direc = readdir(d)) != NULL) {
        // Construye la ruta completa: directorio/archivo
        strcpy(nomfich, nomdir);
        strcat(nomfich, "/");
        strcat(nomfich, direc->d_name);
        
        // Obtiene información del archivo
        stat(nomfich, &datos);
        
        // Si es un archivo regular (no directorio), muestra nombre y tamaño
        if (S_ISREG(datos.st_mode))
            printf("Nombre: %s\t| Tamaño: %ld\n", direc->d_name, datos.st_size);
    }
    
    // Cierra el directorio
    closedir(d);
    return 0;
}

/*****************************************************
 * CONCLUSIONES:
 * - El programa lista eficientemente archivos y sus tamaños
 * - Usa funciones estándar de UNIX para manejo de directorios
 * - Filtra solo archivos regulares, omitiendo directorios
 * - Manejo básico de errores para directorios inexistentes
 *****************************************************/