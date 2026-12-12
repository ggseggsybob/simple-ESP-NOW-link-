
#include "ESPNowLink.h"
#include <string.h>

// Pointer to the receiver's library instance
ESPNowLink* ESPNowLink::instance = nullptr;


// Initialize ESP-NOW sender
bool ESPNowLink::beginSender(const uint8_t receiverMac[]) {

    WiFi.mode(WIFI_STA);

    memcpy(receiverAddress, receiverMac, 6);

    if (esp_now_init() != ESP_OK) {
        return false;
    }

    esp_now_peer_info_t peer = {};

    memcpy(peer.peer_addr, receiverAddress, 6);

    peer.channel = 0;
    peer.encrypt = false;

    if (esp_now_add_peer(&peer) != ESP_OK) {
        return false;
    }

    return true;
}


// Initialize ESP-NOW receiver
bool ESPNowLink::beginReceiver() {

    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK) {
        return false;
    }

    instance = this;

    if (esp_now_register_recv_cb(onReceive) != ESP_OK) {
        instance = nullptr;
        return false;
    }

    return true;
}


// Send a character to the receiver
bool ESPNowLink::sendMessage(char message) {

    uint8_t data = static_cast<uint8_t>(message);

    return esp_now_send(
        receiverAddress,
        &data,
        sizeof(data)
    ) == ESP_OK;
}


// Called automatically when a message arrives
void ESPNowLink::onReceive(
    const esp_now_recv_info_t* info,
    const uint8_t* data,
    int len
) {

    (void)info;

    if (instance == nullptr || data == nullptr || len != 1) {
        return;
    }

    portENTER_CRITICAL(&instance->mux);

    instance->receivedMessage = static_cast<char>(data[0]);
    instance->messageAvailable = true;

    portEXIT_CRITICAL(&instance->mux);
}


// Check whether a message is waiting
bool ESPNowLink::available() {

    portENTER_CRITICAL(&mux);

    bool result = messageAvailable;

    portEXIT_CRITICAL(&mux);

    return result;
}


// Read the latest received message
char ESPNowLink::readMessage() {

    portENTER_CRITICAL(&mux);

    char result = receivedMessage;
    messageAvailable = false;

    portEXIT_CRITICAL(&mux);

    return result;
}
