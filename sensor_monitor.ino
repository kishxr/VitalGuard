#include <Wire.h>
#include <MAX30105.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
MAX30105 sensor;

bool sensorReady;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  dht.begin();
  sensorReady = sensor.begin(Wire);

  if (sensorReady) {
    sensor.setup();
  }
}

void loop() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  Serial.print("Temperature: ");
  Serial.println(temperature);

  Serial.print("Humidity: ");
  Serial.println(humidity);

  if (sensorReady) {
    Serial.print("IR Signal: ");
    Serial.println(sensor.getIR());
  } else {
    Serial.println("Optical sensor unavailable");
  }

  delay(2000);
}