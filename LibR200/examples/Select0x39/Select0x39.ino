/*******************************************************************************************
 *  Autor: Fco. Javier Rodriguez Navarro
 *  WEB: www.pinguytaz.net
 *
 *  Descripción: Ejemplo de lectura 0x39 mediante Select con la libreria LibR200
 ********************************************************************************************/
 // INCLUDES
#include <HardwareSerial.h>
#include <LibR200.h>

// Maximo de etiquetas a leer
#define MAX_TAG 10

 // GLOBALS
HardwareSerial Puerto(2); // definir un Serial para UART2
R200 Lector(&Puerto);

void setup() 
{
  // Inicializa Serial para debug 
  Serial.begin(115200);
  
  Lector.iniciaR200();
  Lector.set_Region(EU);   
  Lector.set_Potencia(26);   
  Lector.set_Firmware(ALL,S0,A,4);  
  uint8_t canales [4] = {4, 7, 10, 13}; // Frecuencia en Hopping recomendadas para Europa (MHz)
  Lector.insertCanales(4,canales);
  Lector.hopping(true);
  Lector.transmisionContinua(false);   // Lectura continua
  t_Demodulador demodulador;
  // Ajusta Thrd en pasos de 32–64 (0x0020)  Mixer_G/IF_G en pasos de 1–2 niveles
  demodulador.campo.Mixer_G = MG_9;  // Ganancia, muy alto(15,16) produciria interferencias y bajo(0-3) podrian dar problemas si se alejan.MG_9
  demodulador.campo.IF_G = IFG_36;   // Ganancia _36 media mejora relacion señal/ruido
  demodulador.campo.Thrd = 0x0180;   // Umbral de decisión 0x01B0 exigente, Permite ver etiquetas con peor RSSI
                                      // Si no lee todas 0x0160 o 0x0140  si duplica  0x01A0 o 0x01C0 y bajar MG y IFG
  Lector.set_Demodulador(demodulador); 
}

void loop()
{ 
  // Realizamos una lectura dcampo de memoria EPC
  uint8_t clave[4] = {0x00,0x00,0x00,0x00};
  t_DatosTag dTag ;

  // Eliminamos Filtro
  uint8_t mask[]={'G','a','r','u','m',0x00};
  Lector.setSelect(obSL, Coincide, BANK_EPC, 32, mask, 5, NoTrunca);
  Serial.println("************************************** Solo lectura");
  Lector.modoSelect(NoPooling); 
  busca();     // Pooling
  if(Lector.leeTAG(clave,BANK_EPC, 0x0000, 0x0006, &dTag))  {  impTagLeida(dTag);  }
  else { Serial.println("No localizada"); }

  
  Serial.println("************************************** No Filtra Nada");
  Lector.modoSelect(Nunca); // 0x00 Todo, 0x01 Nada, 0x02 Solo L/E.
  busca();     // Pooling
  if(Lector.leeTAG(clave,BANK_EPC, 0x0000, 0x0006, &dTag))  {  impTagLeida(dTag);  }
  else { Serial.println("No localizada"); }

  Serial.println("************************************* Filtra pooling y lectura 0x39");
  Lector.modoSelect(Siempre); 
  busca();     // Pooling
  if(Lector.leeTAG(clave,BANK_EPC, 0x0000, 0x0006, &dTag))  {  impTagLeida(dTag);  }
  else { Serial.println("No localizada"); }
  
  delay(8000);
}
