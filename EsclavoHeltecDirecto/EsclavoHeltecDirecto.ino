


#include <SPI.h>           // Librería para SPI
#include <LoRa.h>          // Librería para LoRa

// Pines del módulo LoRa SX1276 para el ESP32
#define LORA_SCK  18    // SPI Clock
#define LORA_MISO 19   // SPI MISO
#define LORA_MOSI 23   // SPI MOSI
#define LORA_SS   5   // LoRa chip select (NSS)
#define LORA_RST  14   // LoRa reset
#define LORA_DIO0 26   // LoRa IRQ (DIO0)

#define OUTPUT_PIN 2   // Pin que se encenderá al recibir datos se encenderá/apagará según la señal

unsigned long lastPacketTime = 0;    // Última vez que se recibió un mensaje válido
const unsigned long timeout = 600; // Tiempo máximo sin paquetes Tiempo límite sin señal (5 segundos)

void setup() {
  Serial.begin(9600);            // Comunicación serial para depurar
  pinMode(OUTPUT_PIN, OUTPUT);   // Configura pin 2 como salida
  digitalWrite(OUTPUT_PIN, LOW); // Pin apagado al inicio

  // Configurar pines LoRa
  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  // Inicia LoRa a 915 MHz
  if (!LoRa.begin(915E6)) {  // Asegúrate de que sea la frecuencia correcta
    Serial.println("Fallo al iniciar LoRa. Revisa conexiones.");
    while (true); // Si falla, se queda aquí
  }

  Serial.println("LoRa receptor iniciado.");
}

void loop() {
  int packetSize = LoRa.parsePacket();     // Verifica si llegó un paquete

  if (packetSize) {                       // Si se recibió algo
    String message = "";
    
    // Leer el contenido del paquete carácter por carácter
    while (LoRa.available()) {
      message += (char)LoRa.read();
    }

    Serial.println("Mensaje recibido: " + message);
    
    if (message == "HELTEC_ON") {
    digitalWrite(OUTPUT_PIN, HIGH); // Encender pin 2
    lastPacketTime = millis();      //Guardar el tiempo actual
    }
  }

  // Apagar el pin si pasó demasiado tiempo sin recibir nada
  if (millis() - lastPacketTime > timeout) {
    digitalWrite(OUTPUT_PIN, LOW);
  }

  delay(10);
}

