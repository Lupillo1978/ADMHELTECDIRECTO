
/*Codigo para el Heltec Wireless para que en cuanto se encienda tambien se
encienda el pin 2 del esp32 (receptor) esto mediante la radiofrecuencia del
modulo sx1276    RGDC/3/08/25      */

#include <SPI.h>                // Librería para comunicación SPI
#include <LoRa.h>               // Librería para comunicación LoRa

// Pines del módulo LoRa (SX1276) para el Heltec Wireless Bridge
#define LORA_SS    18           // Pin CS (Chip Select)
#define LORA_RST   14           // Pin Reset
#define LORA_DIO0  26           // Pin DIO0 (interrupción de datos)

void setup() {
  Serial.begin(9600);           // Inicia la comunicación serial para depuración

  // Configura los pines del módulo LoRa
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  
  // Inicia la comunicación LoRa en la frecuencia deseada (915 MHz en este caso)
  if (!LoRa.begin(915E6)) {  // Ajusta frecuencia si estás en otra región
    Serial.println("LoRa init failed!");
    while (1);// Si falla, se queda aquí
  }

  Serial.println("LoRa sender ready");
  
  // Envia el primer mensaje al iniciar
  LoRa.beginPacket();        // Inicia un nuevo paquete LoRa
  LoRa.print("HELTEC_ON");   // Agrega el mensaje al paquete
  LoRa.endPacket();          // Finaliza y envía el paquete
}

void loop() {
  //Envia el mismo mensaje cada segundo Puedes enviar periódicamente para mantener el estado vivo
  delay(500);               //Espera un segundo
  LoRa.beginPacket();        //Comienza un nuevo paquete
  LoRa.print("HELTEC_ON");   //Escribe el mensaje
  LoRa.endPacket();          //Finaliza y transmite
}

