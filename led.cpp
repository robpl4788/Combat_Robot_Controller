#include "led.h"

#include "Arduino.h"

void LED::begin() {
    pinMode(LED::RED, OUTPUT);
    pinMode(LED::GREEN, OUTPUT);
    pinMode(LED::BLUE, OUTPUT);

    off();
}

void LED::off() {
    digitalWrite(LED::RED, HIGH);
    digitalWrite(LED::GREEN, HIGH);
    digitalWrite(LED::BLUE, HIGH);
}

void LED::red() {
    digitalWrite(LED::RED, LOW);
    digitalWrite(LED::GREEN, HIGH);
    digitalWrite(LED::BLUE, HIGH);
}

void LED::green() {
    digitalWrite(LED::RED, HIGH);
    digitalWrite(LED::GREEN, LOW);
    digitalWrite(LED::BLUE, HIGH);
}

void LED::blue() {
    digitalWrite(LED::RED, HIGH);
    digitalWrite(LED::GREEN, HIGH);
    digitalWrite(LED::BLUE, LOW);
}