#include "drivetrain.h"

#include "Arduino.h"

void DRIVETRAIN::begin() {
    pinMode(left_enable, OUTPUT);
    pinMode(left_dir, OUTPUT);

    pinMode(right_enable, OUTPUT);
    pinMode(right_dir, OUTPUT);

}

void DRIVETRAIN::forward() {
    digitalWrite(left_dir, LOW);
    analogWrite(left_enable, 50);

    digitalWrite(right_dir, LOW);
    analogWrite(right_enable, 100);
}

// Range between -255 and 255
void DRIVETRAIN::drive(int left_speed, int right_speed) {
    if (left_speed >= 0) {
        digitalWrite(left_dir, LOW);
        analogWrite(left_enable, left_speed);
    } else {
        digitalWrite(left_dir, HIGH);
        analogWrite(left_enable, -left_speed);
    }

    if (right_speed >= 0) {
        digitalWrite(right_dir, LOW);
        analogWrite(right_enable, right_speed);
    } else {
        digitalWrite(right_dir, HIGH);
        analogWrite(right_enable, -right_speed);
    }
}

void DRIVETRAIN::stop() {
    analogWrite(left_enable, 0);
    analogWrite(right_enable, 0);
}
