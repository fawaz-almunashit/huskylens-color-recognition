/*
  HuskyLens Color Recognition
  Board  : Arduino Uno
  Sensor : HuskyLens AI vision sensor over I2C (SDA = A4, SCL = A5)

  The HuskyLens recognizes the colors it has learned. The Uno asks for the
  latest result twice a second and prints its ID, position and size.
*/

#include <Wire.h>
#include "HUSKYLENS.h"

const unsigned long SERIAL_BAUD = 115200;
const unsigned long POLL_DELAY_MS = 500;

HUSKYLENS huskylens;

void printField(const __FlashStringHelper *label, int value) {
  Serial.print(label);
  Serial.println(value);
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  Wire.begin();

  while (!huskylens.begin(Wire)) {
    Serial.println(F("HuskyLens connection failed"));
    delay(1000);
  }
  Serial.println(F("HuskyLens connected"));

  while (!huskylens.writeAlgorithm(ALGORITHM_COLOR_RECOGNITION)) {
    Serial.println(F("Color Recognition failed"));
    delay(500);
  }
  Serial.println(F("Color Recognition started"));
}

void loop() {
  if (!huskylens.request()) {
    Serial.println(F("Request failed"));
    delay(POLL_DELAY_MS);
    return;
  }

  if (huskylens.available()) {
    HUSKYLENSResult result = huskylens.read();

    printField(F("Color ID: "), result.ID);
    printField(F("X: "), result.xCenter);
    printField(F("Y: "), result.yCenter);
    printField(F("Width: "), result.width);
    printField(F("Height: "), result.height);
    Serial.println(F("Color detected"));
    Serial.println(F("----------------"));
  } else {
    Serial.println(F("No color detected"));
  }

  delay(POLL_DELAY_MS);
}
