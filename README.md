# HuskyLens Color Recognition with Arduino

[![Build](https://github.com/fawaz-almunashit/huskylens-color-recognition/actions/workflows/build.yml/badge.svg)](https://github.com/fawaz-almunashit/huskylens-color-recognition/actions/workflows/build.yml)

An Arduino Uno reads color detections from a HuskyLens AI vision sensor over I2C and prints the ID, position and size of each detected color.

**Colored object → HuskyLens AI sensor → I2C → Arduino Uno → USB serial → Serial Monitor**

The sensor does the image processing itself, so the Uno only asks for the result and stays free for other work such as driving motors.

## Wiring

| HuskyLens | Arduino Uno |
| --- | --- |
| + (VCC) | 5V |
| − (GND) | GND |
| T (SDA, green wire) | A4 |
| R (SCL, blue wire) | A5 |

## Run it

1. Install the HUSKYLENS library: download `HUSKYLENS.zip` from [HuskyLens/HUSKYLENSArduino](https://github.com/HuskyLens/HUSKYLENSArduino), then choose **Sketch > Include Library > Add .ZIP Library** in the Arduino IDE.
2. On the HuskyLens, set the protocol to **I2C** in General Settings.
3. In Color Recognition mode, point the sensor at a color and press the learning button to teach it.
4. Open `HuskyLens_Color_Recognition/HuskyLens_Color_Recognition.ino`, select **Arduino Uno** and upload.
5. Open the Serial Monitor at **115200** baud.

## Output format

```text
HuskyLens connected
Color Recognition started
Color ID: <1 for the first learned color, 2 for the second, ...>
X: <horizontal center, pixels>
Y: <vertical center, pixels>
Width: <pixels>
Height: <pixels>
Color detected
----------------
```

## Error handling

- The sketch keeps retrying until the sensor answers on the I2C bus.
- A failed request is reported and retried on the next cycle, so a loose cable does not freeze the program.

## Memory use

An Uno has only 2,048 bytes of RAM, and text constants fill it by default. The sketch keeps its messages in flash with the `F()` macro, which cut the RAM by 18%.

| | First version | Current version |
| --- | --- | --- |
| RAM | 1,098 bytes (54%) | **898 bytes (44%)** |
| Flash | 7,766 bytes (24%) | 7,740 bytes (24%) |

---

Built by [Fawaz Saeed Al Munashit](https://github.com/fawaz-almunashit) during the Robotics and AI internship at Smart Methods Est., 2026.
