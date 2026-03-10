/**
 * HelloWorldBlink – ESP32-S3
 *
 * Schnittstellen:
 *   Serial  → USB CDC  (/dev/ttyACM0, nativer USB-JTAG/Serial-Port)
 *   Serial1 → UART0    (/dev/ttyUSB0, CP2102, GPIO43=TX, GPIO44=RX)
 *
 * NeoPixel (WS2812B) – GPIO-Pin je nach Board:
 *   GPIO48 – ESP32-S3-DevKitC-1
 *   GPIO38 – einige andere Boards
 */

#include <Adafruit_NeoPixel.h>

#define NEOPIXEL_PIN  48    // GPIO des NeoPixel – ggf. anpassen
#define NEOPIXEL_NUM   1    // Anzahl LEDs
#define BLINK_MS     500    // Blinkintervall in Millisekunden

// UART-Pins (ESP32-S3 Standard: UART0)
#define UART_TX   43
#define UART_RX   44
#define UART_BAUD 115200

Adafruit_NeoPixel pixel(NEOPIXEL_NUM, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

static uint32_t counter = 0;
static bool ledOn = false;

void setup() {
  // USB-Serial (nativer USB, /dev/ttyACM0)
  Serial.begin(115200);
  unsigned long t = millis();
  while (!Serial && (millis() - t) < 3000) {
    delay(10);
  }

  // Hardware-UART (/dev/ttyUSB0 via CP2102)
  Serial1.begin(UART_BAUD, SERIAL_8N1, UART_RX, UART_TX);

  // NeoPixel initialisieren
  pixel.begin();
  pixel.setBrightness(50);  // 0–255
  pixel.clear();
  pixel.show();

  Serial.println("=== Hello World! (USB-Serial) ===");
  Serial.printf("Chip: ESP32-S3, Flash: 16 MB, PSRAM: 8 MB\n");
  Serial.printf("NeoPixel: GPIO%d, Blinkintervall: %d ms\n", NEOPIXEL_PIN, BLINK_MS);

  Serial1.println("=== Hello World! (UART / CP2102) ===");
  Serial1.printf("Chip: ESP32-S3, Flash: 16 MB, PSRAM: 8 MB\r\n");
}

void loop() {
  ledOn = !ledOn;

  if (ledOn) {
    pixel.setPixelColor(0, pixel.Color(0, 150, 0));  // Grün
  } else {
    pixel.clear();
  }
  pixel.show();

  delay(BLINK_MS);

  counter++;
  Serial.printf("[%lu] Hello World! #%lu\n", millis(), counter);
  Serial1.printf("[%lu] Hello World! #%lu\r\n", millis(), counter);
}
