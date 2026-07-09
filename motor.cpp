#include "motor.h"
#include "Arduino.h"

MOTOR::MOTOR(int enable, int dir) {
    enable_pin = enable;
    dir_pin = dir;
}

void MOTOR::begin(bool inverted) {
    pinMode(enable_pin, OUTPUT);
    pinMode(dir_pin, OUTPUT);

    if (inverted) {
        direction = -1;
    }
}

void MOTOR::set_speed(int speed) {
    speed = constrain(speed, -255, 255);

    if (direction == -1) {
        speed = -speed;
    }

    if (speed >= 0) {
        digitalWrite(dir_pin, LOW);
        analogWrite(enable_pin, speed);
    } else {
        digitalWrite(dir_pin, HIGH);
        analogWrite(enable_pin, -speed);
    }
}

void MOTOR::stop() {
    analogWrite(enable_pin, 0);
}
