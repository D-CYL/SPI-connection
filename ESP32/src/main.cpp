#include <Arduino.h>
#include <SPI.h>

#define SPI_SCK_PIN 18  // klok pin
#define SPI_MISO_PIN 19 // MISO pin (Master In Slave Out) - Data van slave naar master
#define SPI_MOSI_PIN 23 // MOSI pin (Master Out Slave In) - Data van master naar slave
#define SPI_SS_PIN 5    // Chip / Slave Select pin

SPISettings settings(100000, MSBFIRST, SPI_MODE0); // MSBFirst = Most Significant Bit First

uint8_t teller = 0;

void setup()
{
    Serial.begin(115200);
    delay(1000);

    pinMode(SPI_SS_PIN, OUTPUT);
    digitalWrite(SPI_SS_PIN, HIGH);

    SPI.begin( // ESP32 SPI pins configureren
        SPI_SCK_PIN,
        SPI_MISO_PIN,
        SPI_MOSI_PIN,
        SPI_SS_PIN);

    Serial.println();
    Serial.println("SPI test gestart");
    Serial.println("----------------");
}

void loop()
{
    digitalWrite(SPI_SS_PIN, LOW); // Slave activeren door de SS pin laag te maken

    SPI.beginTransaction(settings); // Start de transactie met de SPI instellingen

    uint8_t ontvangen = SPI.transfer(teller); // Verstuur teller en ontvang data van slave

    SPI.endTransaction(); //Einde communicatie met de slave

    digitalWrite(SPI_SS_PIN, HIGH); // Slave deactiveren door de SS pin hoog te maken

    Serial.print("Verstuurd: ");
    Serial.print(teller);

    Serial.print(" | Ontvangen: ");
    Serial.println(ontvangen);

    teller++;

    delay(1000);
}

// Code stuurt eerst een tellerwaarde naar de slave 
// en dan ontvangt het gestuurde data terug van de slave. (regel 38)
// De ontvangen waarde wordt vervolgens weergegeven in de seriële monitor.