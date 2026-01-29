#include <Wire.h>
#include <Adafruit_MLX90614.h>

Adafruit_MLX90614 mlx = Adafruit_MLX90614();

void setup() {
  Serial.begin(115200);
  Wire.begin(D2, D1);   // SDA, SCL

  if (!mlx.begin()) {
    Serial.println("❌ MLX90614 NOT FOUND");
    while (1);
  }

  Serial.println("MLX90614 Ready");
}

void loop() {
  Serial.print("Ambient Temp: ");
  Serial.print(mlx.readAmbientTempC());
  Serial.print(" °C | Object Temp: ");
  Serial.print(mlx.readObjectTempC());
  Serial.println(" °C");

  delay(1000);
}
