#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>

#ifdef _WIN32
#define CLEAR "cls"
#else
#define CLEAR "clear"
#endif

#define LARGO 10
#define ANCHO 10

void generar_tablero();
void mostrar_tablero();
void comprobar_celulas();

/*
17.Find information about Conway's Game of Life. Implement it in C on a 20*20 board, allowing you to choose the initial living cells and the number of generations you want to simulate.

1º Dos estados: vivo o muerto.
2º Cada célula interactúa con los vecinos en todas sus direcciones.
3º Reglas:
    1º Célula viva con menos de 2 células vivas como vecinas, muere.
    2º Célula viva con más de 3 vecinos vivos, muere.
    3º Célula viva con 2-3 vecinos vivos, vive
    4º Célula muerta con 3 vecinos vivos, revive

Las células iniciales indican cómo se va a desarrollar el sistema
*/

const char* CELULA_VIVA="\033[41m \033[0m"; // Rojo
const char* CELULA_MUERTA="\033[107m \033[0m"; // Blanco

const char* MOSTRAR_TABLERO="%s ";
const char* CONTADOR="\nCélulas vivas: %i\nCélulas muertas: %i";

int tablero[LARGO][ANCHO];

int contador_vivas=0;
int contador_muertas=0;

int main() {

    srand(time(NULL));
    generar_tablero();
    while (1) {
        comprobar_celulas();
    }
    return 0;
}

void generar_tablero() {

    // Asignamos las casillas vacías
    for (int contador=0; contador < LARGO; contador++) {
        for (int contador2=0; contador2 < ANCHO; contador2++) {
            tablero[contador][contador2]=(int)CELULA_MUERTA;
        }
    }
    
    // Asignamos las células vivas iniciales
    int maximo_aleatorio_celulas = rand()%(LARGO*ANCHO)/5+10; // 10-90

    for (int contador=0; contador < maximo_aleatorio_celulas; contador++) {
        int largo_aleatorio = rand()%LARGO;
        int ancho_aleatorio = rand()%ANCHO;
        tablero[largo_aleatorio][ancho_aleatorio]=(int)CELULA_VIVA;
        contador_vivas++;
    }
}

void mostrar_tablero() {

    for (int contador=0; contador < LARGO; contador++) {
        printf("\n\n");
        for (int contador2=0; contador2 < ANCHO; contador2++) {
            printf(MOSTRAR_TABLERO, tablero[contador][contador2]);
        }
    }
    printf(CONTADOR, contador_vivas, contador_muertas);
}

void comprobar_celulas() {
    int contador_celulas_vivas=-1;
    /*
    1º Célula viva con menos de 2 células vivas como vecinas, muere.
    2º Célula viva con más de 3 vecinos vivos, muere.
    3º Célula viva con 2-3 vecinos vivos, vive
    4º Célula muerta con 3 vecinos vivos, revive
    */

    // Recorremos todas las posiciones del array
    for (int celda_numero=0; celda_numero < ANCHO; celda_numero++) {

        for (int letra_convertida=0; letra_convertida < LARGO; letra_convertida++) {
            // Seleccionamos la célula viva
            if (tablero[celda_numero][letra_convertida] == (int)CELULA_VIVA) {
                // Recorremos las vecinas
                for (int contador=celda_numero-1; contador <= celda_numero+1; contador++) {
                    for (int contador2=letra_convertida-1; contador2 <= letra_convertida+1; contador2++) {
                        // Que no se salga del tablero
                        if ((contador < ANCHO && contador >= 0) && (contador2 < LARGO && contador2 >=0)) {
                            // Si alguna célula vecina está viva, contador de vivas interno +1
                            if (tablero[contador][contador2] == (int)CELULA_VIVA) contador_celulas_vivas++;
                        }
                    }
                }
                // 1º Célula viva con menos de 2 células vivas como vecinas, muere.
                // 2º Célula viva con más de 3 vecinos vivos, muere.
                // 3º Célula viva con 2-3 vecinos vivos, vive
                if (contador_celulas_vivas != 2 && contador_celulas_vivas != 3 ) tablero[celda_numero][letra_convertida] = (int)CELULA_MUERTA;
                contador_celulas_vivas=-1;

            } else if (tablero[celda_numero][letra_convertida] == (int)CELULA_MUERTA) { // Celula muerta
                // Recorremos las vecinas
                for (int contador=celda_numero-1; contador <= celda_numero+1; contador++) {
                    for (int contador2=letra_convertida-1; contador2 <= letra_convertida+1; contador2++) {
                        // Que no se salga del tablero y que no se seleccione a si misma
                        if ((contador < ANCHO && contador >= 0) && (contador2 < LARGO && contador2 >=0)) {
                            if (tablero[contador][contador2] == (int)CELULA_VIVA) contador_celulas_vivas++;
                        }
                    }
                }
                // 4º Célula muerta con 3 vecinos vivos, revive
                if (contador_celulas_vivas == 2) tablero[celda_numero][letra_convertida] = (int)CELULA_VIVA;
                contador_celulas_vivas=-1;
            }
            
            mostrar_tablero();
            puts("");
            system(CLEAR);
        }
    }
}
