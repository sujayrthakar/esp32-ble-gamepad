#include <Arduino.h>
#include <BleGamepad.h>
// ================================================================
// PIN DEFINITIONS
// ================================================================
#define BTN_X       19
#define BTN_CIRCLE 22
#define BTN_TRIANGLE 23
#define BTN_SQUARE 21
#define BTN_R1 18
#define BTN_R2 5
#define BTN_L1 13
#define BTN_L2 12
#define BTN_START 26
#define BTN_SELECT 25
#define BTN_PS      27
#define BTN_R3 33
#define BTN_L3 34
#define JOY_LX 36
#define JOY_LY 39
#define JOY_RX 35
#define JOY_RY 32



// ================================================================
// CONFIG
// ================================================================
#define NUM_BUTTONS 13
#define JOY_MIN          0
#define JOY_MAX 4095
#define BLE_MIN          0
#define BLE_MAX 32737
#define BLE_MID 16368
#define DEADZONE       150
#define DEBOUNCE_MS 5


// ================================================================
// BUTTON MAPS
// ================================================================
const uint8_t btnPins[NUM_BUTTONS] = {
 BTN_X, BTN_CIRCLE, BTN_TRIANGLE, BTN_SQUARE,
 BTN_R1, BTN_R2, BTN_L1, BTN_L2,
 BTN_START, BTN_SELECT, BTN_PS,
 BTN_R3, BTN_L3
};
const uint8_t btnMap[NUM_BUTTONS] = {
 BUTTON_1, // X        →A
BUTTON_2, // Circle → B
 BUTTON_4, // Triangle → Y
 BUTTON_3, // Square → X
 BUTTON_6, // R1        → RB
 BUTTON_8, // R2        → RT
 BUTTON_5, // L1        → LB
 BUTTON_7, // L2        → LT
 BUTTON_10, // Start
 BUTTON_9, // Select
 BUTTON_11, // PS
 BUTTON_12, // R3
 BUTTON_13 // L3
};


bool lastBtnState[NUM_BUTTONS] = {false};
unsigned long lastDebounceTime[NUM_BUTTONS] = {0};
BleGamepad bleGamepad("Tech Talkies Gamepad", "TT", 100);
BleGamepadConfiguration config;


// ================================================================
// JOYSTICK HELPER
// ================================================================
int16_t processAxis(uint16_t raw, bool invert = false) {
    uint16_t center = JOY_MAX / 2;
    if (abs((int)raw - (int)center) < DEADZONE) return BLE_MID;
    if (invert) raw = JOY_MAX - raw;
    return (int16_t) map(raw, JOY_MIN, JOY_MAX, BLE_MIN, BLE_MAX);
}
// ================================================================
// SETUP
// ================================================================
void setup() {
    Serial.begin(115200);
    delay(500);


    for (int i = 0; i < NUM_BUTTONS; i++) {
        uint8_t pin = btnPins[i];
        if (pin == 34 || pin == 35 || pin == 36 || pin == 39) {
            pinMode(pin, INPUT);
        } else {
            pinMode(pin, INPUT_PULLUP);
        }
    }
    config.setAutoReport(false);
    config.setControllerType(CONTROLLER_TYPE_GAMEPAD);
    config.setButtonCount(NUM_BUTTONS);
    config.setHatSwitchCount(0);
    config.setVid(0x045e);
    config.setPid(0x028e);
    config.setAxesMin(BLE_MIN);
    config.setAxesMax(BLE_MAX);


    bleGamepad.begin(&config);
    Serial.println("BLE Gamepad started. Waiting for connection...");
}
// ================================================================
// LOOP
// ================================================================
void loop() {
    if (!bleGamepad.isConnected()) return;
    unsigned long now = millis();
    // Buttons with debounce
    for (int i = 0; i < NUM_BUTTONS; i++) {
    bool pressed = !digitalRead(btnPins[i]);
        if (pressed != lastBtnState[i]) {
            if ((now - lastDebounceTime[i]) >= DEBOUNCE_MS) {
                lastDebounceTime[i] = now;
lastBtnState[i] = pressed;
                if (pressed) bleGamepad.press(btnMap[i]);
                else bleGamepad.release(btnMap[i]);
            }
        }
    }


    // Left joystick → movement
    int16_t lx = processAxis(analogRead(JOY_LX), false);
    int16_t ly = processAxis(analogRead(JOY_LY), true);


    // Right joystick → camera
    int16_t rx = processAxis(analogRead(JOY_RX), false);
    int16_t ry = processAxis(analogRead(JOY_RY), true);
    bleGamepad.setLeftThumb(lx, ly); // movement
bleGamepad.setZ(rx);            // camera horizontal
    bleGamepad.setRZ(ry);         // camera vertical
    bleGamepad.sendReport();
    delay(10);
}
