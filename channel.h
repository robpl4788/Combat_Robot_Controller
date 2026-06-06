#ifndef CHANNEL_H
#define CHANNEL_H

class CHANNEL {
  private:
    int channel_pin;

    const int signal_min = 1000;
    const int signal_max = 2000;

    const int output_min = -255;
    const int output_max = 255;


    volatile unsigned long last_rise_time = 0;

    volatile unsigned long last_fall_time = 0;

    long last_measurement = 0;

    unsigned long measurement_timeout = 500000; // microseconds

    int dead_zone = 20;

  public:
    CHANNEL(int pin) : channel_pin(pin) {}

    void begin();
    int read_channel();

    void channel_pin_change();

    bool data_valid();
};





#endif
