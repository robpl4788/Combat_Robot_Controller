#include "channel.h"

#include "Arduino.h"

void CHANNEL::begin() {
    pinMode(channel_pin, INPUT_PULLUP);
}

void CHANNEL::channel_pin_change() {
    if (digitalRead(channel_pin) == HIGH) {
        last_rise_time = micros();
    } else {
        last_fall_time = micros();
    }
}

int CHANNEL::read_channel() {
    long new_measurement = last_fall_time - last_rise_time;
    Serial.println(new_measurement);
    if (new_measurement > 900 and
        new_measurement < 2100) {
        last_measurement = new_measurement;
        last_measurement = constrain(last_measurement, signal_min, signal_max);
    }

    
    
    int last_result =  map(last_measurement, signal_min, signal_max, output_min, output_max);

    int result = constrain(last_result, output_min, output_max);

    if (abs(result) < dead_zone) {
        result = 0;
    }   

    return result;//result;
}



bool CHANNEL::data_valid() {
    unsigned long current_time = micros();
    return (current_time - last_rise_time < measurement_timeout)
       and (current_time - last_fall_time < measurement_timeout)
       and (last_rise_time != 0)
       and (last_fall_time != 0);
    }