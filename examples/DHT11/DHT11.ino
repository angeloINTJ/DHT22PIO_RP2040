/**
 * @file DHT11.ino
 * @brief Minimal example — read DHT11 temperature and humidity using PIO.
 *
 * Demonstrates the non-blocking read pattern: request → poll → retrieve.
 * A simple blocking wrapper is used here for clarity.
 *
 * Wiring:
 *   GP15 ──┬── DHT11 Data (pin 2)
 *          │
 *        4.7kΩ
 *          │
 *        3.3V
 *
 * Open Serial Monitor at 115200 baud to see the output.
 *
 * @note Most DHT11 modules work with this library's ~1.56 ms wake-up pulse
 *       despite the datasheet specifying ≥18 ms. If you get persistent
 *       ERROR_TIMEOUT, your DHT11 may be a strict-spec unit — try a DHT22.
 */

#include <DHTBus.h>
#include <DHT11PIO.h>

/// GPIO pin connected to the DHT11 data line
static const uint SENSOR_PIN = 15;

/// PIO-backed DHT bus (using PIO block 0)
DHTBus bus(pio0);

/// DHT11 high-level driver
DHT11PIO sensor(bus);

void setup() {
    Serial.begin(115200);
    while (!Serial) { delay(10); }

    Serial.println("=== DHT11PIO — Basic Reading ===\n");

    if (!bus.begin(SENSOR_PIN)) {
        Serial.println("FATAL: Could not initialize PIO (no free SM or memory).");
        while (true) { delay(1000); }
    }

    Serial.println("PIO initialized. Reading every 3 seconds...\n");
}

void loop() {
    // Step 1: Start an async reading
    sensor.requestReading(SENSOR_PIN);

    // Step 2: Poll until complete (simple blocking approach)
    while (sensor.getState() == DHT11PIO::WAITING_PIO) {
        sensor.update();
    }

    // Step 3: Check the result
    float temp, hum;
    if (sensor.getResults(temp, hum)) {
        Serial.print("Temperature: ");
        Serial.print(temp, 1);
        Serial.print(" °C  |  Humidity: ");
        Serial.print(hum, 1);
        Serial.println(" %RH");
    } else {
        char err[64];
        sensor.getLastErrorString(err, sizeof(err));
        Serial.println(err);
        sensor.reset();
    }

    // DHT11 requires at least 1 second between readings
    delay(3000);
}
