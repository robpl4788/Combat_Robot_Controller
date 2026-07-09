
#include "led.h"
#include "channel.h"
// #include "motor.h"
#include "stepper.h"

LED led;
const int channel_1_pin = 1;
const int channel_2_pin = 0;
const int channel_3_pin = 16;
// const int channel_4_pin = 15;


CHANNEL steer_channel(channel_1_pin);
CHANNEL drive_channel(channel_2_pin);
CHANNEL lift_channel(channel_3_pin);
// CHANNEL channel_4(channel_4_pin);

// MOTOR left_motor(10, 9);
// MOTOR right_motor(8, 7);
// MOTOR lift_motor(11, 12)

STEPPER left_motor(10, 8, 9, 7, false);

// the setup function runs once when you press reset or power the board
void setup() {
  led.begin();

  steer_channel.begin();
  drive_channel.begin();
  lift_channel.begin();
  // channel_4.begin();

  attachInterrupt(digitalPinToInterrupt(channel_1_pin), []() { steer_channel.channel_pin_change(); }, CHANGE);
  attachInterrupt(digitalPinToInterrupt(channel_2_pin), []() { drive_channel.channel_pin_change(); }, CHANGE);
  attachInterrupt(digitalPinToInterrupt(channel_3_pin), []() { lift_channel.channel_pin_change(); }, CHANGE);
  // attachInterrupt(digitalPinToInterrupt(channel_4_pin), []() { channel_4.channel_pin_change(); }, CHANGE);
  
  left_motor.begin();
  
  Serial.swap(1);
  Serial.begin(9600);
  Serial.println("Combat Robot Controller Initialized");
  Serial.println("-------------------------------");

  left_motor.set_speed(100);
}



// the loop function runs over and over again forever
void loop() {
  left_motor.update();

  // if (steer_channel.data_valid() and drive_channel.data_valid() ) {
  //   led.green();
  //   int left_speed =  drive_channel.read_channel() + steer_channel.read_channel();
  //   int right_speed = drive_channel.read_channel() - steer_channel.read_channel();
  //   int lift_speed = lift_channel.read_channel();


  //   Serial.println("Left: ");
  //   Serial.println(left_speed);
  //   Serial.println("Right: ");
  //   Serial.println(right_speed);
  //   Serial.println("Lift: ");
  //   Serial.println(lift_speed);


  //   left_motor.set_speed(left_speed);
  //   right_motor.set_speed(right_speed);
  //   lift_motor.set_speed(lift_speed);


  //   Serial.println("----");


  // } else {

  //   led.red();

  //   left_motor.stop();
  //   right_motor.stop();
  //   lift_motor.stop();

  //   Serial.println("Stop: ");

  //   Serial.println("----");

  // }
}