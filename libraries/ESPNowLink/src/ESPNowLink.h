
#ifndef ESPNOWLINK_H
#define ESPNOWLINK_H

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <freertos/FreeRTOS.h>

class ESPNowLink {
public:

    // Initialize as sender
    bool beginSender(const uint8_t receiverMac[]);

    // Initialize as receiver
    bool beginReceiver();

    // Send a character
    bool sendMessage(char message);

    // Check if a message has arrived
    bool available();

    // Read the received message
    char readMessage();


private:

    static ESPNowLink* instance;

    uint8_t receiverAddress[6] = {};

    char receivedMessage = 0;
    bool messageAvailable = false;

    portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

    // ESP-NOW receive callback
    static void onReceive(
        const esp_now_recv_info_t* info,
        const uint8_t* data,
        int len
    );
};

#endif
