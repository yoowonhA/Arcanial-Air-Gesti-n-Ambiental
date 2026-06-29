#include <stdio.h>
#include "zonas.h"
#include "archivos.h"
#include "validaciones.h"

int main() {
    ZonaMonitoreo zonas[MIN_ZONAS];
    int opcion;
    int sector_elegido;
    int datos_ingresados = 0; 

    printf("===========================================================\n");
    printf("         ARCANIAL AIR - SISTEMA DE GESTION AMBIENTAL       \n");
    printf("===========================================================\n");
    printf("Registros historicos de 29 dias cargados con exito.\n");
    
    
    cargarDatosEjemplo(zonas);
    
    do {
        printf("\n--- MENU PRINCIPAL DE CONTROL DE CALIDAD DEL AIRE ---\n");
        printf("1. Registrar datos climáticos y contaminantes de HOY (Dia 30)\n");
        printf("2. Mostrar estado general y reportes de todas las zonas\n");
        printf("3. Evaluar alertas epidemiologicas y consejos de salud publica\n");
        printf("4. Exportar el informe consolidado a la computadora (.txt)\n");
        printf("5. Salir del sistema\n");
        printf("Seleccione una opcion [1-5]: ");
        
        opcion = leerEnteroValido(1, 5);
        
        switch(opcion) {
            case 1:
                printf("\n--- SELECCIONE EL SECTOR URBANO A REGISTRAR ---\n");
                for(int i = 0; i < MIN_ZONAS; i++) {
                    printf("%d. %s\n", i + 1, zonas[i].nombre);
                }
                printf("Elija el numero del sector (1-5): ");
                sector_elegido = leerEnteroValido(1, MIN_ZONAS);
                int idx = sector_elegido - 1;
                
                printf("\n--- Registrando datos de HOY para: %s ---\n", zonas[idx].nombre);
                
                
                zonas[idx].co2_actual = leerFloatValido(0.0, 10000.0, "Ingrese nivel de CO2 (0.0 - 10000.0 ug/m3): ");
                zonas[idx].so2_actual = leerFloatValido(0.0, 5000.0,  "Ingrese nivel de SO2 (0.0 - 5000.0 ug/m3): ");
                zonas[idx].no2_actual = leerFloatValido(0.0, 5000.0,  "Ingrese nivel de NO2 (0.0 - 5000.0 ug/m3): ");
                zonas[idx].pm25_actual = leerFloatValido(0.0, 500.0,   "Ingrese nivel de PM2.5 (0.0 - 500.0 ug/m3): ");
                
                printf("\n--- Factores Atmosfericos de la zona ---\n");
                zonas[idx].temperatura = leerFloatValido(-5.0, 45.0, "Temperatura actual (-5 a 45 C): ");
                zonas[idx].velocidad_viento = leerFloatValido(0.0, 120.0, "Velocidad del viento (0 a 120 km/h): ");
                zonas[idx].humedad = leerFloatValido(0.0, 100.0, "Porcentaje de humedad (0 a 100%%): ");
                
                
                calcularPromediosHistoricos(zonas);
                predecirNivelesFuturos(zonas);
                
                datos_ingresados = 1;
                printf("\nLas mediciones del dia 30 fueron procesadas correctamente.\n");
                break;
                
            case 2:
                if (!datos_ingresados) {
                    printf("ALERTA: Primero debe registrar los datos de hoy en la Opcion 1.\n");
                    break;
                }
                printf("\n--- REPORTE DE SITUACION ACTUAL Y PRONOSTICOS ---\n");
                for(int i = 0; i < MIN_ZONAS; i++) {
                    printf("\nSector: %s\n", zonas[i].nombre);
                    printf("  -> PM2.5 Hoy: %.2f ug/m3 | Historico (29d): %.2f ug/m3\n", zonas[i].pm25_actual, zonas[i].promedio_historico_pm25);
                    printf("  -> Pronostico proximas 24h: %.2f ug/m3\n", zonas[i].prediccion_24h);
                    printf("  -> Gases -> CO2: %.1f | SO2: %.1f | NO2: %.1f\n", zonas[i].co2_actual, zonas[i].so2_actual, zonas[i].no2_actual);
                }
                break;
                
            case 3:
                if (!datos_ingresados) {
                    printf("ALERTA: No hay datos recolectados hoy para evaluar alertas.\n");
                    break;
                }
                emitirAlertasYRecomendaciones(zonas);
                break;
                
            case 4:
                if (!datos_ingresados) {
                    printf("ALERTA: Registre datos antes de exportar el balance final.\n");
                    break;
                }
                exportarReporteArchivo(zonas);
                break;
        }
    } while(opcion != 5);

    return 0;
}