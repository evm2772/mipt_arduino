#include <Arduino.h>
#define AN_PIN A0

int data;
unsigned long start = 0;
unsigned long curr;
void setup() {
// write your initialization code here
    Serial.begin(9600);
    pinMode(AN_PIN, INPUT);
    //Serial.println("Hello!");
}

void loop() {
    curr = millis();
    if (curr - start > 100) {
        data = analogRead(AN_PIN);
        Serial.println(data);
        start = curr;
    }
}
// write your code here