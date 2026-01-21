// Valori caratteristici dell'NTC 
const float R0 = 10000.0;     // Resistenza dell'NTC a 25°C
const float T0 = 298.15;      // Temperatura di riferimento (25°C in Kelvin)
const float BETA = 3950.0;    // Costante Beta del sensore
const float R_FIXED = 10000.0; // Resistenza fissa del partitore

// Variabili per la lettura non bloccante
unsigned long lastRead = 0;
const unsigned long interval = 2000; // 2 secondi

void setup() {
  Serial.begin(115200); // Apro la comunicazione seriale
}

void loop() {
  unsigned long now = millis(); // Tempo attuale da quando Arduino è acceso

  // Controllo se sono passati 2 secondi dall'ultima lettura
  if (now - lastRead >= interval) {
    lastRead = now; // Aggiorno il tempo dell'ultima lettura

    int adc = analogRead(A0); // Leggo il valore analogico dal partitore

    // Calcolo della resistenza dell'NTC usando la formula del partitore
    float Rntc = R_FIXED * (4095.0 / adc - 1.0); // <-- corretto per ADC a 12 bit

    // Applico la formula Beta per ricavare la temperatura in Kelvin
    float invT = (1.0 / T0) + (1.0 / BETA) * log(Rntc / R0);
    float T = (1.0 / invT) - 273.15; // Conversione da Kelvin a °C

    // Stampo la temperatura con due decimali
    Serial.print("Temperatura: ");
    Serial.print(T, 2);
    Serial.println(" °C");
  }
}