// Blynk authentication token (from the Blynk app)
#define BLYNK_AUTH_TOKEN "qDrecvauqoJ5UhPhbHk_QlJvs4aeKppm" // Template Token 
#define BLYNK_TEMPLATE_ID "TMPL2-KafZKYg"  // Template ID
#define BLYNK_TEMPLATE_NAME "Smart Sprout" // Template Name

// Include libraries
#include <ESP8266WiFi.h>            // Wi-Fi for ESP8266
#include <BlynkSimpleEsp8266.h>     // Blynk library for ESP8266
#include <DHT.h>                    // DHT sensor library
#include <Blynk/BlynkTimer.h>       // BlynkTimer

// Wi-Fi credentials
char ssid[] = "Iphone";
char pass[] = "MYESP8266";

// Pin Definitions
#define DHTPIN D4              // DHT sensor connected to D4
#define soilMoisturePin A0     // Soil moisture sensor connected to A0
#define pumpPin D2             // Water pump control connected to D2
#define DHTTYPE DHT11          // DHT 11 sensor

// Objects
DHT dht(DHTPIN, DHTTYPE);  // Initialize DHT sensor
BlynkTimer timer;  // Use BlynkTimer instead of SimpleTimer

// Moisture threshold (for automatic watering)
int moistureThreshold = 30;  // Set threshold at 30% for automatic watering

// Function prototypes
void checkSoilMoisture();
void updateBlynk();
void controlPump(int state); // Function to control the pump from Blynk

void setup() {
  Serial.begin(9600);

  // Initialize Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Initialize DHT sensor
  dht.begin();

  // Setup pins
  pinMode(pumpPin, OUTPUT);
  digitalWrite(pumpPin, LOW);  // Ensure pump is off initially

  // Timer setup
  timer.setInterval(10000L, checkSoilMoisture);  // Check soil every 10 seconds
  timer.setInterval(2000L, updateBlynk);         // Update Blynk every 2 seconds

  Serial.println("System Initialized!");
}

// Blynk Button for manual pump control (on V0)
BLYNK_WRITE(V0) {
  int pumpState = param.asInt();  // Read the state of the Blynk button (0 or 1)
  Serial.print("Manual pump control: ");
  Serial.println(pumpState);
  controlPump(pumpState);  // Control pump based on Blynk button state
}

// Function to check soil moisture and control pump automatically
void checkSoilMoisture() {
  int moistureLevel = analogRead(soilMoisturePin);  // Read soil moisture
 /* int moisturePercent = map(moistureLevel, 1023, 0, 0, 100); */
  int moisturePercent = map(moistureLevel,1023, 0, 0, 100);

  // Log soil moisture level
  Serial.print("Soil Moisture Level (%): ");
  Serial.println(moisturePercent);

  // Update Blynk with soil moisture level
  Blynk.virtualWrite(V1, moisturePercent); // Send moisture level to Blynk on Virtual Pin V1

  // Automatic control based on soil moisture
  if (moisturePercent < moistureThreshold) {
    Serial.println("Soil is dry, automatically watering the plant...");
    controlPump(HIGH);          // Turn on pump
    delay(5000);                 // Run pump for 5 seconds (adjust as needed)
    controlPump(LOW);            // Turn off pump
  } else {
    Serial.println("Soil moisture sufficient.");
    controlPump(LOW);
  }
}

// Function to control the pump
void controlPump(int state) {
  digitalWrite(pumpPin, state); // Control the pump
  if (state == HIGH) {
    Serial.println("Pump ON");
  } else {
    Serial.println("Pump OFF");
  }
}

// Function to update data on the Blynk app
void updateBlynk() {
  float temperatureC = dht.readTemperature();  // Read temperature in Celsius
  float temperatureF = (temperatureC * 9.0 / 5.0) + 32.0;  // Convert to Fahrenheit
  float humidity = dht.readHumidity();  // Read humidity

  // Send data to Blynk app
  Blynk.virtualWrite(V5, temperatureF);  // Send Fahrenheit temperature to Blynk on Virtual Pin V5
  Blynk.virtualWrite(V6, humidity);      // Send humidity to Blynk on Virtual Pin V6

  Serial.print("Temperature (°F): ");
  Serial.println(temperatureF);
  Serial.print("Humidity (%): ");
  Serial.println(humidity);
}

// Loop function required by Arduino
void loop() {
  Blynk.run();   // Run Blynk
  timer.run();   // Run the BlynkTimer
}

