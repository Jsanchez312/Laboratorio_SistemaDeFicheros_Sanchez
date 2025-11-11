/*****************************************************
 * PONTIFICIA UNIVERSIDAD JAVERIANA
 * 
 * Materia: Sistemas Operativos
 * Docente: J. Corredor, PhD
 * Autor: Juan Pablo Sanchez
 * Programa: ficherosLab02.c
 * Fecha: 2025-11-11
 * Tema: Información detallada de ficheros y directorios
 * 
 * Descripcion:
 * Programa que recibe un nombre de directorio y muestra los nombres
 * de ficheros y directorios que contiene. Muestra los modos, permisos
 * de lectura, verificación de directorios y fecha de modificación
 * para archivos modificados en los últimos 10 días.
 *****************************************************/

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

int main() {
    char nomdir[256], nomfich[512];
    DIR *d;
    struct dirent *rd1;
    struct stat atr;
    time_t fecha;
    int er;

    printf("Nombre directorio: ");
    fgets(nomdir, sizeof(nomdir), stdin);
    nomdir[strlen(nomdir)-1] = '\0'; // Eliminar salto de línea
    fecha = time(NULL); // Tiempo actual inicializado en null
    
    if ((d = opendir(nomdir)) == NULL) {
        printf("No existe ese directorio\n");
        return -1;
    } else {
        while ((rd1 = readdir(d)) != NULL) {
            // Ignorar los directorios . y ..
            if (strcmp(rd1->d_name, ".") == 0 || strcmp(rd1->d_name, "..") == 0) 
                continue;

            // Construir ruta completa
            strcpy(nomfich, nomdir);
            strcat(nomfich, "/");
            strcat(nomfich, rd1->d_name);
            printf("Fichero/directorio: %s\n", nomfich);
            er = stat(nomfich, &atr);

            if (er != 0) continue; // Si falla stat, continuar
            
            printf("Modo: %o\n", atr.st_mode);

            // Verificar permisos de lectura
            if (atr.st_mode & S_IRUSR)
                printf("Permiso R para propietario: Si\n");
            else
                printf("Permiso R para propietario: No\n");

            // Verificar si es directorio
            if (S_ISDIR(atr.st_mode))
                printf("Es un directorio: Si\n");
            else
                printf("Es un directorio: No\n");

            // Mostrar fecha para archivos modificados en últimos 10 días
            if (S_ISREG(atr.st_mode)) {
                if ((fecha - 10*24*60*60) < atr.st_mtime) {
                    printf("FICHERO: %s, fecha modificacion: %s", 
                           rd1->d_name, ctime(&atr.st_mtime));
                }
            }
            printf("\n");
        }
        closedir(d);
    }
    return 0;
}

/*****************************************************
 * CONCLUSIONES:
 * - El programa muestra información detallada de archivos y directorios
 * - Verifica permisos de lectura para el propietario
 * - Identifica correctamente si es directorio o archivo regular
 * - Filtra solo archivos modificados en los últimos 10 días
 * - Maneja errores 
 *****************************************************/