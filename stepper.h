#ifndef STEPPER_H
#define STEPPER_H

class STEPPER
{
private:
    int enable_pin_a;
    int enable_pin_b;


    int dir_pin_a;
    int dir_pin_b;
    int direction = 1; // 1 for forward, -1 for reverse
    bool dir_inverted; // true to invert rotation direction, false to keep it normal

    long last_step_time_us = 0;
    long next_step_time_us = 0;
    long step_interval_us = 0;
    long max_step_interval_us = 382500; // Maximum interval between steps in microseconds

    int current_step = 0; // Current step position

public:
    STEPPER(int enable_a, int enable_b, int dir_a, int dir_b, bool inverted = false);
    void begin();
    void set_speed(int speed);
    void stop();
    void update();
};


#endif