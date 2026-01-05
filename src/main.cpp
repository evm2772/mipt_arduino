#include <Arduino.h>
#define PIN_LED 2
#define PIN_BTN A1
#define Tm 10

static int currentValue;
static int led_read;

void setup() {
    Serial.begin(9600);
    Serial.println("Hello!");
    pinMode(PIN_LED, OUTPUT);
    pinMode(PIN_BTN, INPUT);
}

void loop() {
    /*
     *  bounce
     */
    currentValue = digitalRead(PIN_BTN);
    Serial.println(currentValue);
    if (currentValue == 1)
    {
        led_read =  digitalRead(PIN_LED);
        if (led_read == 0) {
            digitalWrite(PIN_LED, HIGH);
        }
        else {
            digitalWrite(PIN_LED, LOW);

        }
    }
}
