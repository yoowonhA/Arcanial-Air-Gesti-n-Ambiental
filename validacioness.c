#include <stdio.h>
#include "validaciones.h"


int leerEnteroValido(int min, int max) {
    int valor;
    int resultadoScanf;
    char caracterSiguiente;
    
    while (1) {
        
        
        char primerCarac = getchar();
        
        if (primerCarac == '\n') {
            printf("ERROR: No puede dejar el campo vacio. Ingrese un numero: ");
            continue;
        }
        
        
        if (primerCarac == ' ' || primerCarac == '\t') {
            int soloEspacios = 1;
            char temp;
            while ((temp = getchar()) != '\n') {
                if (temp != ' ' && temp != '\t') {
                    ungetc(temp, stdin); 
                    soloEspacios = 0;
                    break;
                }
            }
            if (soloEspacios) {
                printf("ERROR: Entrada invalida (solo espacios). Ingrese un numero: ");
                continue;
            }
        } else {
            
            ungetc(primerCarac, stdin);
        }

        resultadoScanf = scanf("%d", &valor);
        
        if (resultadoScanf != 1) {
            printf("ERROR: Entrada invalida. Por favor, ingrese un numero: ");
            while (getchar() != '\n'); 
        } else {
            caracterSiguiente = getchar();
            
            if (caracterSiguiente != '\n') {
                printf("ERROR: Entrada invalida (no se permiten letras junto al numero). Intente de nuevo: ");
                while (getchar() != '\n');
            } 
            else if (valor < min || valor > max) {
                printf("ERROR: Numero fuera de rango (%d - %d). Intente de nuevo: ", min, max);
            } else {
                return valor; 
            }
        }
    }
}


float leerFloatValido(float min, float max, const char* mensaje) {
    float valor;
    int resultadoScanf;
    char caracterSiguiente;
    
    printf("%s", mensaje);
    while (1) {
        char primerCarac = getchar();
        
        if (primerCarac == '\n') {
            printf("ERROR: El campo no puede estar vacio. Intente de nuevo: ");
            continue;
        }
        
        if (primerCarac == ' ' || primerCarac == '\t') {
            int soloEspacios = 1;
            char temp;
            while ((temp = getchar()) != '\n') {
                if (temp != ' ' && temp != '\t') {
                    ungetc(temp, stdin);
                    soloEspacios = 0;
                    break;
                }
            }
            if (soloEspacios) {
                printf("ERROR: Entrada invalida (solo espacios). Intente de nuevo: ");
                continue;
            }
        } else {
            ungetc(primerCarac, stdin);
        }

        resultadoScanf = scanf("%f", &valor);
        
        if (resultadoScanf != 1) {
            printf("ERROR: Datos invalidos (Letras no permitidas). Intente de nuevo: ");
            while (getchar() != '\n'); 
        } else {
            caracterSiguiente = getchar();
            
            if (caracterSiguiente != '\n') {
                printf("ERROR: Entrada invalida (no se permiten letras junto al valor). Intente de nuevo: ");
                while (getchar() != '\n');
            }
            else if (valor < min || valor > max) {
                printf("ERROR: Valor fuera de los limites reales (%.1f a %.1f). Intente de nuevo: ", min, max);
            } else {
                return valor;
            }
        }
    }
}