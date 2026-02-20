#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

// --- НАСТРОЙКИ ---
#define POT_PIN 4            // Пин потенциометра
#define SCREEN_WIDTH 128     // Ширина OLED
#define SCREEN_HEIGHT 64     // Высота OLED
#define OLED_RESET -1
#define I2C_SDA 8
#define I2C_SCL 9

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

static BLEUUID HR_SERVICE_UUID((uint16_t)0x180D);
static BLEUUID HR_CHAR_UUID((uint16_t)0x2A37);

BLEAdvertising* pAdvertising = nullptr;
BLECharacteristic* pHRChar = nullptr;
uint8_t hrmData[2] = {0x00, 0};

void setup() {
    Serial.begin(115200);
    while(!Serial) { delay(10); }

    Serial.println("\n=== BLE Beacon Started ===");

    // Инициализация дисплея
    Wire.begin(I2C_SDA, I2C_SCL);

    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("OLED failed at 0x3C, trying 0x3D");
        if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
            Serial.println("OLED failed");
        } else {
            Serial.println("OLED OK at 0x3D");
        }
    } else {
        Serial.println("OLED OK at 0x3C");
    }

    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("BLE Beacon");
    display.display();

    // Инициализация BLE
    Serial.println("Init BLE...");
    BLEDevice::init("Fake Heart Sensor");

    BLEServer* pServer = BLEDevice::createServer();
    BLEService* pHRService = pServer->createService(HR_SERVICE_UUID);
    pHRChar = pHRService->createCharacteristic(
        HR_CHAR_UUID,
        BLECharacteristic::PROPERTY_NOTIFY
    );

    pHRService->start();

    pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(HR_SERVICE_UUID);
    pAdvertising->setScanResponse(false);

    Serial.println("Starting advertising...");
    BLEDevice::startAdvertising();

    Serial.println("Beacon Started");
}

void loop() {
    int potValue = analogRead(POT_PIN);
    int bpm = map(potValue, 0, 4095, 0, 180);

    Serial.printf("Pot: %d | BPM: %d\n", potValue, bpm);

    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(10, 10);
    display.print("BPM: ");
    display.println(bpm);

    display.setTextSize(1);
    display.setCursor(10, 45);
    display.println("Beacon Mode");
    display.display();

    // Отправка данных через characteristic
    hrmData[1] = (uint8_t)bpm;
    if(pHRChar) {
        pHRChar->setValue(hrmData, 2);
        pHRChar->notify();
    }

    delay(200);
}
