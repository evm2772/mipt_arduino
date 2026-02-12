#include <Arduino.h>
#include "DHT.h"
#include <TFT.h>  // Arduino LCD library
#include "DFRobot_AHT20.h"

#define DHTPIN 2     // Digital pin connected to the DHT sensor

// Uncomment whatever type you're using!
#define DHTTYPE DHT11   // DHT 11

// pin definitions for the Uno
#define cs   10
#define dc   9
#define rst  8

#define Y1 40
#define Y2 90
#define L_SIZE_TITLE 2
#define L_SIZE_TEXT 4

// create an instance of the library
TFT TFTscreen = TFT(cs, dc, rst);
// Temperature sensor
DHT dht(DHTPIN, DHTTYPE);
//---
DFRobot_AHT20 aht20;



// char array to print to the screen
char sensorPrintout[8];
char sensorPrintout2[8];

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

    //I2C T-sensor AHT30
    Serial.begin(9600);
    uint8_t status;
    while((status = aht20.begin()) != 0) {
        Serial.print("AHT20 sensor initialization failed. error status : ");
        Serial.println(status);
        delay(1000);
    }
}

void loop() {
    float t = dht.readTemperature();
    //float h = dht.readHumidity();
    // Read the value of the sensor on A0
    String sensorValT = String(int(t)) + " C";
    // convert the reading to a char array
    sensorValT.toCharArray(sensorPrintout, 8);

    // set the font color
    TFTscreen.stroke(0, 255, 0);
    // print the sensor value
    TFTscreen.text(sensorPrintout, 0, Y1);
    // wait for a moment

    // erase the text you just wrote
    //TFTscreen.stroke(0, 0, 0);
    //TFTscreen.text(sensorPrintout, 0, 20);

    if(aht20.startMeasurementReady(/* crcEn = */true)) {
        float t2 = aht20.getTemperature_C();
        //float h2 = dht.readHumidity();
        sensorValT = String(int(t2)) + " C";
        // convert the reading to a char array
        sensorValT.toCharArray(sensorPrintout2, 8);

        // set the font color
        TFTscreen.stroke(0, 0, 255);
        // print the sensor value
        TFTscreen.text(sensorPrintout2, 0, Y2);
        // wait for a moment




        /*
        Serial.print("temperature(-40~85 C): ");
        // Get temp in Celsius (℃), range -40-80℃
        Serial.print(aht20.getTemperature_C());
        Serial.print(" C, ");
        // Get temp in Fahrenheit (F)
        Serial.print(aht20.getTemperature_F());
        Serial.print(" F\t");
        Serial.print("humidity(0~100): ");
        // Get relative humidity (%RH), range 0-100℃
        Serial.print(aht20.getHumidity_RH());
        Serial.println(" %RH");
        */
    }

    delay(10000);
    // erase the text you just wrote
    TFTscreen.stroke(0, 0, 0);

    // convert the reading to a char array
    //sensorValT.toCharArray(sensorPrintout, 8);
    TFTscreen.text(sensorPrintout, 0, Y1);
    //sensorValT.toCharArray(sensorPrintout2, 8);
    TFTscreen.text(sensorPrintout2, 0, Y2);

}
