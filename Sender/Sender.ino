
#include <ESPNowLink.h>

#define BUTTON_PIN 18

// Receiver's MAC address
uint8_t receiverAddress[] = {
    0xAC, 0xEB, 0xE6, 0xDB, 0x43, 0x74
};

ESPNowLink radio;

bool radioReady = false;

int previousState = HIGH;


void setup() {

    Serial.begin(115200);

    // Configure button
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    // Initialize ESP-NOW
    radioReady = radio.beginSender(receiverAddress);

    if (!radioReady) {
        Serial.println("Sender initialization failed!");
        return;
    }

    Serial.println("Sender ready!");
}


void loop() {

    if (!radioReady) {
        return;
    }

    int buttonState = digitalRead(BUTTON_PIN);

    // Only send when the button changes state
    if (buttonState != previousState) {

        char message = (buttonState == LOW) ? '1' : '0';

        if (radio.sendMessage(message)) {

            Serial.print("Sent: ");
            Serial.println(message);

        } else {

            Serial.println("Sending failed!");

        }

        previousState = buttonState;
    }

    delay(30);
}
