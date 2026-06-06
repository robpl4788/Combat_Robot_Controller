#ifndef DRIVETRAIN_H
#define DRIVETRAIN_H

class DRIVETRAIN
{
private:
    const int left_enable = 10;
    const int left_dir = 9;
    const int right_enable = 8;
    const int right_dir = 7;
public:
    void begin();
    void forward();
    void drive(int left_speed, int right_speed);
    void stop();

};



#endif