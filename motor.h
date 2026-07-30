#ifndef MOTOR_H
#define MOTOR_H

class MOTOR
{
private:
    int enable_1_pin;
    int enable_2_pin;
    int direction = 1; // 1 for forward, -1 for reverse

public:
    MOTOR(int enable_1, int enable_2);
    void begin(bool inverted);
    void set_speed(int speed);
    void stop();
};


#endif