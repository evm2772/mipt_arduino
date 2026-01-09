#include <Arduino.h>
#define AN_PIN A0
#define PWM_PIN 6

int sensor;
int pwm_data = 0.; //Analog value for PWM 0 < pwm_data < 255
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


AverageWindow<long, 10> aver;

void setup() {
// write your initialization code here
    Serial.begin(9600);
    pinMode(AN_PIN, INPUT);
    pinMode(PWM_PIN, OUTPUT);
    Serial.println("Hello!");
}

void loop() {
        sensor = analogRead(AN_PIN);
        data_m = map(analogRead(AN_PIN), 0, 1023, 0, 255);
        data_m = constrain(data_m, 0, 255) -50;
        pwm_data = (int)aver.filter(data_m);
        pwm_data = constrain(pwm_data, 0, 255);
        analogWrite(PWM_PIN, pwm_data);
}
