#ifndef LED_H
#define LED_H

class LED
{
private:
    enum color
    {
        RED = 15,
        GREEN = 16,
        BLUE = 0,
    };
public:
    void begin();
    void off();
    void red();
    void green();
    void blue();
};


#endif