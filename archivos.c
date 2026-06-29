#include <stdio.h>
#include "archivos.h"
#include "zonas.h" 

void exportarReporteArchivo(ZonaMonitoreo *zonas) {
    FILE *archivo = fopen("reporte_contaminacion.txt", "w");
    
    if (archivo == NULL) {
        printf("Error al abrir el archivo de reportes.\n");
        return;
    }
    
    
    fprintf(archivo, "===========================================================\n");
    fprintf(archivo, "       ARCANIAL AIR - REPORTE INTEGRAL DE GESTION AMBIENTAL\n");
    fprintf(archivo, "===========================================================\n\n");
    
    for (int i = 0; i < MIN_ZONAS; i++) {
        fprintf(archivo, "Zona: %s\n", zonas[i].nombre);
        fprintf(archivo, "Nivel PM2.5 registrado hoy: %.2f ug/m3\n", zonas[i].pm25_actual);
        fprintf(archivo, "Promedio mensual PM2.5 (30 dias): %.2f ug/m3\n", zonas[i].promedio_historico_pm25);
        fprintf(archivo, "Prediccion atmosferica (Proximas 24h): %.2f ug/m3\n", zonas[i].prediccion_24h);
        fprintf(archivo, "Monitoreo de gases -> CO2: %.1f | SO2: %.1f | NO2: %.1f ug/m3\n", 
                zonas[i].co2_actual, zonas[i].so2_actual, zonas[i].no2_actual);
        fprintf(archivo, "Factores climaticos -> Temp: %.1f C | Viento: %.1f km/h | Humedad: %.1f%%\n", 
                zonas[i].temperatura, zonas[i].velocidad_viento, zonas[i].humedad);
        
        if (zonas[i].prediccion_24h > LIMITE_OMS_PM25) {
            fprintf(archivo, "Estado de alerta: EXCEPCION DE LIMITES (Requiere intervencion urgente)\n");
        } else {
            fprintf(archivo, "Estado de alerta: BAJO EL LIMITE MAXIMO PERMITIDO (Seguro)\n");
        }
        fprintf(archivo, "-----------------------------------------------------------\n");
    }
    
    fclose(archivo);
    printf("\nDatos guardados con exito por Arcanial Air en 'reporte_contaminacion.txt'.\n");
}