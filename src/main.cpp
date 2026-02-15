#include <Arduino.h>
#include "DHT.h"
#include <TFT.h>  // Arduino LCD library
#include "DFRobot_AHT20.h"
#include <GyverTimers.h>

// pin definitions for the Uno
#define cs   10
#define dc   9
#define rst  8

#define Y1 40
#define Y2 90
#define L_SIZE_TITLE 2
#define L_SIZE_TEXT 4
// === Display setup
// Create an instance of the library
TFT TFTscreen = TFT(cs, dc, rst);
// Chars array to print to the screen
char sensorPrintout[8];
char sensorPrintout2[8];

// === Temperature sensors setup
#define DHTPIN 2     // Digital pin connected to the DHT sensor
#define DHTTYPE DHT11   // DHT 11
DHT dht(DHTPIN, DHTTYPE);
// AHT30 (lib for 20th works)
DFRobot_AHT20 aht20;

void setup() {
    dht.begin();
    // Put this line at the beginning of every sketch that uses the GLCD:
    TFTscreen.begin();
    // clear the screen with a black background
    TFTscreen.background(0, 0, 0);
    // write the static text to the screen
    // set the font color to white
    TFTscreen.stroke(255, 255, 255);
    // set the font size
    TFTscreen.setTextSize(L_SIZE_TITLE);
    // write the text to the top left corner of the screen
    TFTscreen.text("Temperature C :\n ", 0, 0);
    // set the font size very large for the loop
    TFTscreen.setTextSize(L_SIZE_TEXT);

    //I2C T-sensor AHT30 start
    Serial.begin(9600);
    uint8_t status;
    while((status = aht20.begin()) != 0) {
        Serial.print("AHT20 sensor initialization failed. error status : ");
        Serial.println(status);
        delay(1000);
    }
    // Timer:
    Timer1.setFrequency(1);
    Timer1.enableISR(); //запускаем прерывание 1 таймера
    Serial.print("Setup finished...\n");
}

volatile int counter1 = 1;
volatile int counter2 = 1;
#define EVM_MULT_1 6 //  Измерение раз в (EVM_MULT_1 - 1) сек
#define EVM_MULT_2 11 // Измерение раз в (EVM_MULT_2 - `) сек

ISR(TIMER1_A)
{
    counter1++;
    counter2++;
}

float t1 = 0.0;
float t2 = 0.0;
void loop() {
    //Serial.println(counter1 % 10);
    if (counter1 % EVM_MULT_1 == 0) {
        // ERASE
        String sensorValT = String(int(t1)) + " C";
        // convert the reading to a char array
        sensorValT.toCharArray(sensorPrintout, 8);
        TFTscreen.stroke(0, 0, 0);
        TFTscreen.text(sensorPrintout, 0, Y1);
        // POPULATE
        t1 = dht.readTemperature();
        sensorValT = String(int(t1)) + " C";
        // convert the reading to a char array
        sensorValT.toCharArray(sensorPrintout, 8);
        // set the font color
        TFTscreen.stroke(0, 255, 0);
        // print the sensor value
        TFTscreen.text(sensorPrintout, 0, Y1);

        Serial.println("counter 1");
        counter1 = 1;
    }

    if (counter2 % EVM_MULT_2 == 0) {
        // POPULATE
        if(aht20.startMeasurementReady(/* crcEn = */true)) {
            // ERASE
            String sensorValT = String(int(t2)) + " C";
            sensorValT.toCharArray(sensorPrintout, 8);
            TFTscreen.stroke(0, 0, 0);
            TFTscreen.text(sensorPrintout, 0, Y2);
            t2 = aht20.getTemperature_C();;
            sensorValT = String(int(t2)) + " C";
            // convert the reading to a char array
            sensorValT.toCharArray(sensorPrintout, 8);
            // set the font color
            TFTscreen.stroke(0, 0, 255);
            // print the sensor value
            TFTscreen.text(sensorPrintout, 0, Y2);
        }

        Serial.println("counter 2");
        counter2 = 1;
    }

}