#include "stepper.h"
#include "Arduino.h"

STEPPER::STEPPER(int enable_a, int enable_b, int dir_a, int dir_b, bool inverted) {
    enable_pin_a = enable_a;
    enable_pin_b = enable_b;
    dir_pin_a = dir_a;
    dir_pin_b = dir_b;
    dir_inverted = inverted;
}

void STEPPER::begin() {
    pinMode(enable_pin_a, OUTPUT);
    pinMode(enable_pin_b, OUTPUT);
    pinMode(dir_pin_a, OUTPUT);
    pinMode(dir_pin_b, OUTPUT);

}

void STEPPER::set_speed(int speed) {
    speed = constrain(speed, -255, 255);

    if (dir_inverted) {
        speed = -speed;
    }

    if (speed >= 0) {
        direction = 1;
    } else {
        direction = -1;
    }

    if (speed == 0) {
        stop();
        step_interval_us = 0;
        next_step_time_us = 0;
    } else {
        step_interval_us = max_step_interval_us / abs(speed); // Convert speed to microseconds per step
    }

}

void STEPPER::stop() {
    analogWrite(enable_pin_a, 0);
    analogWrite(enable_pin_b, 0);
}

void STEPPER::update() {
    long current_time_us = micros();

    if (step_interval_us > 0 && current_time_us >= next_step_time_us) {
        // Perform a step
        if (current_step == 0) {
            digitalWrite(dir_pin_a, LOW);
            digitalWrite(dir_pin_b, LOW);
        } else if (current_step == 1) {
            digitalWrite(dir_pin_a, HIGH);
            digitalWrite(dir_pin_b, LOW);
        } else if (current_step == 2) {
            digitalWrite(dir_pin_a, HIGH);
            digitalWrite(dir_pin_b, HIGH);
        } else if (current_step == 3) {
            digitalWrite(dir_pin_a, LOW);
            digitalWrite(dir_pin_b, HIGH);
        }

        current_step = (current_step + direction + 4) % 4; // Update step position with wrap-around

        Serial.println(current_step);

        analogWrite(enable_pin_a, 200); // Enable the stepper motor
        analogWrite(enable_pin_b, 200);

        // Update the next step time
        next_step_time_us = next_step_time_us + step_interval_us;
    }
}
