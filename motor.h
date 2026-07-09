#ifndef MOTOR_H
#define MOTOR_H

class MOTOR
{
private:
    int enable_pin;
    int dir_pin;
    int direction = 1; // 1 for forward, -1 for reverse

public:
    MOTOR(int enable, int dir);
    void begin(bool inverted);
    void set_speed(int speed);
    void stop();
};


#endif