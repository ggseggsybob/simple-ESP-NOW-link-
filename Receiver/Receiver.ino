#include <ESPNowLink.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN 8

ESPNowLink radio;

Adafruit_NeoPixel led(
    1,
    LED_PIN,
    NEO_GRB + NEO_KHZ800
);

bool radioReady = false;


void setup() {

    Serial.begin(115200);

    // Initialize RGB LED
    led.begin();
    led.setBrightness(50);
    led.clear();
    led.show();

    // Initialize ESP-NOW
    radioReady = radio.beginReceiver();

    if (!radioReady) {
        Serial.println("Receiver initialization failed!");
        return;
    }

    Serial.println("Receiver ready!");
}


void loop() {

    if (!radioReady) {
        return;
    }

    // Check for incoming messages
    if (radio.available()) {

        char message = radio.readMessage();

        if (message == '1') {

            // Turn LED blue
            led.setPixelColor(
                0,
                led.Color(0, 0, 255)
            );

            led.show();

            Serial.println("BLUE ON");
        }

        else if (message == '0') {

            // Turn LED off
            led.clear();
            led.show();

            Serial.println("LED OFF");
        }
    }
}
