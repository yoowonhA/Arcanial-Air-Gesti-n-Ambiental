#ifndef ZONAS_H
#define ZONAS_H

#define MIN_ZONAS 5
#define DIAS_HISTORICO 29 
#define LIMITE_OMS_PM25 15.0

typedef struct {
    char nombre[50];
    
    float co2_actual;
    float so2_actual;
    float no2_actual;
    float pm25_actual;
    
    
    float temperatura;
    float velocidad_viento;
    float humedad;
    
    
    float historico_pm25[DIAS_HISTORICO];
    float promedio_historico_pm25;
    float prediccion_24h;
} ZonaMonitoreo;

void cargarDatosEjemplo(ZonaMonitoreo *zonas);
void calcularPromediosHistoricos(ZonaMonitoreo *zonas);
void predecirNivelesFuturos(ZonaMonitoreo *zonas);
void emitirAlertasYRecomendaciones(ZonaMonitoreo *zonas);

#endif