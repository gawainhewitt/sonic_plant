/*
Simple arduino sketch to show one MPR121 board working triggering wav files using the
Teensy Audio shield on a Teensy 4

Four note polyphonic with note stealing

Use standard address is tied to Ground which gives the default address of 0x5A

gawainhewitt.co.uk
https://github.com/gawainhewitt
*/

#include "constants.h"
#include "mpr121.h"
#include "wavFilePlayer.h"
#include "reboot.h"

void setup() {
Serial.begin(9600);
init_mpr121();
init_player();
pinMode(rebootButton, INPUT_PULLUP);
pinMode(volumePin, INPUT);
pinMode(LED_PIN, OUTPUT);
delay(500);
}


void loop() {

    // int knob = analogRead(volumePin); // knob = 0 to 1023
    // float gain = (float)knob / 1023.0;
    // float gain = 0.5;
    // // // Serial.print("Gain is: ");
    // // // Serial.println(gain);
    // // // delay(500);
    // amp1.gain(gain);
    // amp2.gain(gain);

    if(digitalRead(rebootButton) == LOW){
        doReboot();
    }

    MPR121.updateAll();

    for (int i = 0; i < 12; i++) {
        if (MPR121.isNewTouch(i)) {
            Serial.print("electrode ");
            Serial.print(i, DEC);
            Serial.println(" was just touched");
            playSound(i);
            digitalWrite(LED_PIN, HIGH);
        } else if (MPR121.isNewRelease(i)) {
            digitalWrite(LED_PIN, LOW);
        }
    }
}

