#ifndef LED_H
#define LED_H

class LED
{
private:
    enum color
    {
        RED = 3,
        GREEN = 4,
        BLUE = 5,
    };
public:
    void begin();
    void off();
    void red();
    void green();
    void blue();
};


#endif