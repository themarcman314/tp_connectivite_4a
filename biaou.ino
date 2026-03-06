#include <DHT.h>

#define DHTPIN 7
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.setTimeout(1000);
  Serial.begin(115200);
  dht.begin(24);  // see https://adafruit.github.io/DHT-sensor-library/html/class_d_h_t.html#a5fea0c753872b62f0ea423b03b6a0ac0
}

void loop() {
  static bool is_reading = false;
  String in = Serial.readStringUntil('\n');
  if (!is_reading) {
    if (in.compareTo("start") == 0) {
      is_reading = true;
    }
  }
  if (is_reading) {
    if (in.compareTo("stop") == 0) {
      is_reading = false;
    }
  }
  if (is_reading) {
    float humidity = dht.readHumidity();
    float temp = dht.readTemperature();
    Serial.print("humidité ");
    Serial.print(humidity);
    Serial.println("%");
    Serial.print("temperature ");
    Serial.print(temp);
    Serial.println("°C");
  }
}
