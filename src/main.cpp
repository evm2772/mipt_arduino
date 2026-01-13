#include <Arduino.h>
//Пин подключен к ST_CP(12 Синронизация ("защелкивание") выходов) входу 74HC595
#define latchPin 8
//Пин подключен к DS(14 дата) входу 74HC595
#define dataPin 11
//Пин подключен к SH_CP(11 Вход для тактовых импульсов) входу 74HC595
#define clockPin 12

uint8_t snake = 0b00000111;
byte shift = 0;
void setup() {
    pinMode(latchPin, OUTPUT);
    pinMode(clockPin, OUTPUT);
    pinMode(dataPin, OUTPUT);
}
uint8_t rotate_left(const uint8_t n, const uint8_t bits)
{
    return (n << bits) | (n >> (8 - bits));
}

void loop() {
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, snake);
    digitalWrite(latchPin, HIGH);
    // пауза перед следующей итерацией
    delay(40);
    snake = rotate_left(snake, 1);
}