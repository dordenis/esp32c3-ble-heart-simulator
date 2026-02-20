# ESP32-C3 BLE Heart Rate Simulator

ESP32-C3 устройство, которое симулирует BLE датчик пульса (Heart Rate Monitor) и транслирует данные в реальном времени.

## Возможности

- **Симуляция датчика пульса** — потенциометр имитирует изменение BPM (0-180)
- **BLE Heart Rate Service** — стандартный сервис 0x180D
- **OLED дисплей** — отображает текущее значение BPM
- **Beacon режим** — трансляция данных без подключения
- **Поддержка смартфонов** — совместим с nRF Connect, BLE Scanner и др.

## Схема работы

```
┌──────────────────┐     ┌───────────────────┐     ┌──────────────────┐
│ Потенциометр     │────>│ ESP32-C3          │────>│ Смартфон         │
│ (0-3.3V)         │ ADC │ (BLE HR Simulator)│ BLE │ (nRF Connect)    │
└──────────────────┘     └───────────────────┘     └──────────────────┘
                               │
                               ↓
                         ┌──────────┐
                         │ OLED 128x64 │
                         │ Display  │
                         └──────────┘
```

## Используемые библиотеки

| Библиотека | Версия | Автор |
|------------|--------|-------|
| Adafruit GFX Library | 1.12.4 | Adafruit |
| Adafruit SSD1306 | 2.5.16 | Adafruit |
| Adafruit BusIO | 1.17.4 | Adafruit |
| BLE | 3.3.7 | Espressif Systems |
| Wire | 3.3.7 | Espressif Systems |
| SPI | 3.3.7 | Espressif Systems |

### Установка библиотек

```bash
# Через Arduino CLI
arduino-cli lib install "Adafruit GFX Library"
arduino-cli lib install "Adafruit SSD1306"

# Или через Arduino IDE Library Manager
```

## Hardware

### Требуемые компоненты

| Компонент | Описание |
|-----------|----------|
| ESP32-C3 | Микроконтроллер (ESP32-C3 Zero, ESP32-C3 DevKit) |
| OLED 128x64 | SSD1306 I2C дисплей |
| Потенциометр | 10kΩ - 100kΩ |

### Подключения

```
ESP32-C3          OLED SSD1306
========          ============
3.3V    --------> VCC
GND     --------> GND
GPIO 8  --------> SDA
GPIO 9  --------> SCL

ESP32-C3          Потенциометр
========          =============
GPIO 4  --------> Средний вывод (Wiper)
3.3V    --------> Один крайний вывод
GND     --------> Другой крайний вывод
```

## Компиляция и загрузка

### Требования

- Arduino CLI 0.24+ или Arduino IDE 2.0+
- Пакет esp32:esp32 версии 3.3.7+

### Компиляция

```bash
# Через Arduino CLI
arduino-cli compile -b esp32:esp32:esp32c3:CDCOnBoot=cdc ./esp32-ble-heart-simulator

# Загрузка
arduino-cli upload -p /dev/ttyACM0 -b esp32:esp32:esp32c3:CDCOnBoot=cdc ./esp32-ble-heart-simulator
```

### Настройка Arduino IDE

1. Добавьте URL платы: `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
2. Установите плату "ESP32C3 Dev Module"
3. Выберите порт и загрузите скетч

## BLE сервисы

### Сервер (для телефона)

- **Service UUID:** `0x180D` (Heart Rate Service)
- **Characteristic UUID:** `0x2A37` (Heart Rate Measurement)
- **Свойства:** NOTIFY

### Формат данных

```
Байт 0: 0x00 (флаг 8-бит формата)
Байт 1: Пульс (0-180 BPM)
```

## Подключение смартфона

1. Установите **nRF Connect** (iOS/Android) или аналогичное приложение
2. Загрузите прошивку на ESP32
3. Вращайте потенциометр для изменения BPM
4. В nRF Connect найдите устройство **"Fake Heart Sensor"**
5. Подключитесь к устройству
6. Найдите сервис **0x180D** (Heart Rate)
7. Найдите характеристику **0x2A37**
8. Нажмите **Subscribe** (иконка колокольчика)

Теперь телефон получает данные о пульсе в реальном времени!

## OLED дисплей

```
BLE Beacon
BPM: 85
Beacon Mode
```

### Элементы дисплея

| Элемент | Описание |
|---------|----------|
| BLE Beacon | Заголовок |
| BPM: XX | Текущее значение пульса |
| Beacon Mode | Режим работы |

## Конфигурация

Изменить диапазон BPM можно в файле прошивки:

```cpp
#define POT_PIN 4            // Пин потенциометра
int bpm = map(potValue, 0, 4095, 0, 180);  // Диапазон 0-180 BPM
```

## Структура проекта

```
esp32c3-ble-heart-simulator/
├── esp32c3-ble-heart-simulator.ino  # Исходный код прошивки
└── README.md                        # Документация
```

## Версии

- **v1.0** — Первая версия
  - Симуляция датчика пульса через потенциометр
  - BLE Heart Rate Service (0x180D)
  - OLED дисплей с отображением BPM
  - Beacon режим трансляции

## Применение

- **Тестирование приложений** — проверка работы с BLE пульсометрами
- **Отладка** — симуляция различных значений пульса
- **Обучение** — изучение BLE Heart Rate Profile
- **Прототипирование** — быстрая проверка идей

## Совместимость

Устройство работает с любыми приложениями, поддерживающими стандартный **Heart Rate Service (0x180D)**:

- nRF Connect (iOS/Android)
- BLE Scanner (iOS/Android)
- LightBlue (iOS/Android)
- Pulse Rate Monitor (Android)
- И другие

## Лицензия

MIT License

## Авторы

- Denis Orden

## Ссылки

- [GitHub репозиторий](https://github.com/dordenis/esp32c3-ble-heart-simulator)
- [Heart Rate Service Specification](https://www.bluetooth.com/specifications/specs/heart-rate-service-1-0/)
- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
