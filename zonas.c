#include <stdio.h>
#include <string.h>
#include "zonas.h"

void cargarDatosEjemplo(ZonaMonitoreo *zonas) {
    
    strcpy(zonas[0].nombre, "Zona Norte (Carapungo)");
    strcpy(zonas[1].nombre, "Zona Centro (Centro Historico)");
    strcpy(zonas[2].nombre, "Zona Sur (El Camal)");
    strcpy(zonas[3].nombre, "Zona Belisario (Universitaria)");
    strcpy(zonas[4].nombre, "Zona Centro-Norte (Iñaquito)");

    
    for (int i = 0; i < MIN_ZONAS; i++) {
        
        zonas[i].co2_actual = 0.0;
        zonas[i].so2_actual = 0.0;
        zonas[i].no2_actual = 0.0;
        zonas[i].pm25_actual = 0.0;
        zonas[i].temperatura = 15.0;
        zonas[i].velocidad_viento = 12.0;
        zonas[i].humedad = 65.0;

        
        for (int j = 0; j < DIAS_HISTORICO; j++) {
            zonas[i].historico_pm25[j] = 12.0 + (float)(j % 5) * 1.5; 
        }
    }
}

void calcularPromediosHistoricos(ZonaMonitoreo *zonas) {
    for (int i = 0; i < MIN_ZONAS; i++) {
        float suma = 0.0;
        for (int j = 0; j < DIAS_HISTORICO; j++) {
            suma += zonas[i].historico_pm25[j];
        }
        
        suma += zonas[i].pm25_actual;
        zonas[i].promedio_historico_pm25 = suma / (DIAS_HISTORICO + 1);
    }
}

void predecirNivelesFuturos(ZonaMonitoreo *zonas) {
    for (int i = 0; i < MIN_ZONAS; i++) {
        
        float base_prediccion = (zonas[i].pm25_actual * 0.7) + (zonas[i].promedio_historico_pm25 * 0.3);
        
        
        if (zonas[i].velocidad_viento < 5.0) {
            zonas[i].prediccion_24h = base_prediccion * 1.15;
        } else {
            zonas[i].prediccion_24h = base_prediccion * 0.95; 
        }
    }
}

void emitirAlertasYRecomendaciones(ZonaMonitoreo *zonas) {
    printf("\n===========================================================\n");
    printf("         ALERTAS EPIDEMIOLOGICAS Y CONSEJOS DE SALUD       \n");
    printf("===========================================================\n");

    for (int i = 0; i < MIN_ZONAS; i++) {
        printf("\nSector: %s\n", zonas[i].nombre);
        printf("  -> Pronostico PM2.5 (24h): %.2f ug/m3 (Limite OMS: %.1f ug/m3)\n", zonas[i].prediccion_24h, LIMITE_OMS_PM25);
        
        if (zonas[i].prediccion_24h > LIMITE_OMS_PM25) {
            printf("  ALERTA PREVENTIVA: Excede los limites de la OMS.\n");
            printf("  Recomendaciones de mitigación:\n");
            printf("    - [Social] Restriccion temporal de actividades industriales en el sector.\n");
            printf("    - [Salud] Se sugiere a los ciudadanos usar mascarilla KN95 y evitar hacer ejercicio al aire libre.\n");
            printf("    - [Ambiental] Implementacion de desvios vehiculares para reducir el trafico en horas pico.\n");
        } else {
            printf("  ESTADO: El aire es limpio y seguro. No se requieren restricciones el dia de hoy.\n");
        }
        printf("-----------------------------------------------------------\n");
    }
}