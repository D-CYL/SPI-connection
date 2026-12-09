#include <Arduino.h>
#include "SPIslave.h"

// #define PB4 4

float waarde = 0.0;

float berekenSpanning(float adcInput) {
  return adcInput / 1023.0f * 3.3f;
}

void mijnFunctie() {
  static uint8_t data = 0b00000011;
  data = SPIslave.transfer(data);
}

void setup() {
  SPIslave.begin(mijnFunctie); // Start de SPI slave met de callback functie mijnFunctie
}

void loop() {  
  int adcWaarde = analogRead(A2); // Lees de analoge waarde van pin A2
  waarde = berekenSpanning(adcWaarde); // Bereken de spanning op basis van de analoge waarde (nog geen LDR)

  SPIslave.sleep(); // Wacht op een SPI transactie van de master
}