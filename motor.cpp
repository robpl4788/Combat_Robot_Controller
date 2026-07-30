#include "motor.h"
#include "Arduino.h"

MOTOR::MOTOR(int enable_1, int enable_2) {
    enable_1_pin = enable_1;
    enable_2_pin = enable_2;
}

void MOTOR::begin(bool inverted) {
    pinMode(enable_1_pin, OUTPUT);
    pinMode(enable_2_pin, OUTPUT);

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
        analogWrite(enable_2_pin, 0);
        analogWrite(enable_1_pin, speed);
    } else {
        analogWrite(enable_2_pin, -speed);
        analogWrite(enable_1_pin, 0);
    }
}

void MOTOR::stop() {
    analogWrite(enable_1_pin, 0);
    analogWrite(enable_2_pin, 0);
}
