#include <Arduino.h>
#define AN_PIN A0

int sensor;
float data = 0.;
long data_m;
unsigned long start = 0;
unsigned long curr;

template <typename T, uint8_t N>
class AverageWindow {
    public:
        float filter(T val) {
            _sum += val;
            if (++_i >= N)
                _i = 0;
            _sum -= _buffer[_i];
            _buffer[_i] = val;
            return (float)_sum / N;
        }
    private:
        T _buffer[N] = {};
        T _sum = 0;
        uint8_t _i = 0;
    };


AverageWindow<long, 15> aver;

void setup() {
// write your initialization code here
    Serial.begin(9600);
    pinMode(AN_PIN, INPUT);
    //Serial.println("Hello!");
}

void loop() {
    curr = millis();
    if (curr - start > 100) {
        sensor = analogRead(AN_PIN);
        data_m = map(analogRead(AN_PIN), 0, 1023, 0, 100);
        data_m = constrain(data_m, 0, 100);
        data = aver.filter(data_m);
        Serial.println(data);
        start = curr;
    }
}
