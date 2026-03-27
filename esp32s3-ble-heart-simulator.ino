#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h> 

// Параметры дисплея
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// I2C пины (ESP32-S3)
#define I2C_SDA 12
#define I2C_SCL 13

// I2C адрес дисплея (0x3C или 0x3D)
#define OLED_ADDRESS 0x3C

// Объект дисплея
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire);

static BLEUUID HR_SERVICE_UUID((uint16_t)0x180D);
static BLEUUID HR_CHAR_UUID((uint16_t)0x2A37);

BLEAdvertising* pAdvertising = nullptr;
BLECharacteristic* pHRChar = nullptr;
uint8_t hrmData[2] = {0x00, 0};

const int pinSW = 10;
const int pinDT = 9;
const int pinCLK = 8;

// Переменные для вращения (volatile обязателен)
volatile int counter = 0;
volatile uint8_t state = 0;

// ПРЕРЫВАНИЕ только для вращения
void IRAM_ATTR handleEncoder() {
    uint8_t s = (digitalRead(pinSW) << 1) | digitalRead(pinDT);
    if (s != (state & 0x03)) {
        state = (state << 2) | s;
        if ((state & 0xFF) == 0x4B) counter++;
        else if ((state & 0xFF) == 0x87) counter--;
    }
}

class MyServerCallback : public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) override {
        Serial.println("Phone connected!");
    }
    
    void onDisconnect(BLEServer* pServer) override {
        Serial.println("Phone disconnected");
        // Перезапускаем рекламу, чтобы телефон мог снова подключиться
        BLEDevice::startAdvertising();
    }
};

void setup() {
    Serial.begin(115200);

    pinMode(pinCLK, INPUT_PULLUP);
    pinMode(pinDT, INPUT_PULLUP);
    pinMode(pinSW, INPUT_PULLUP);

    // Вешаем прерывания ТОЛЬКО на вращение
    attachInterrupt(digitalPinToInterrupt(pinSW), handleEncoder, CHANGE);
    attachInterrupt(digitalPinToInterrupt(pinDT), handleEncoder, CHANGE);

    Wire.begin(I2C_SDA, I2C_SCL);
    display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("BLE Start");
    display.display();

    // Инициализация BLE
    Serial.println("Init BLE...");

    BLEDevice::init("Fake Heart Sensor");
    BLEServer* pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallback());
    BLEService* pHRService = pServer->createService(HR_SERVICE_UUID);
    pHRChar = pHRService->createCharacteristic(
        HR_CHAR_UUID,
        BLECharacteristic::PROPERTY_NOTIFY
    );
    pHRChar->addDescriptor(new BLE2902());

    pHRService->start();

    pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(HR_SERVICE_UUID);

    pAdvertising->setAppearance(0x0340); // Иконка пульсометра (Generic Heart Rate Sensor)
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);
    pAdvertising->setMaxPreferred(0x12);

    BLEDevice::startAdvertising();

}

void loop() {
    hrmData[1] = (uint8_t)counter;
    pHRChar->setValue(hrmData, 2);
    pHRChar->notify();

    Serial.print(" | BPM: ");
    Serial.println(counter);

    display.clearDisplay();
    display.setCursor(0, 20);
    display.setTextSize(2);
    display.print("BPM: ");
    display.println(counter);
    display.display();

    delay(100);
}
