
#include "led.h"
#include "channel.h"
#include "motor.h"
#include "Arduino.h"
#include <Servo_megaTinyCore.h>

LED led;
const int channel_1_pin = 3; // PA7
const int channel_2_pin = 4; // PB5
// const int channel_3_pin = 16; 
const int channel_4_pin = 5; // PB4
const int servo_pin = 2; //PA6


CHANNEL steer_channel(channel_1_pin);
CHANNEL drive_channel(channel_2_pin);
// CHANNEL lift_channel(channel_3_pin);
CHANNEL channel_4(channel_4_pin);

MOTOR left_motor(8, 9);
MOTOR right_motor(10, 11);

Servo self_righter;

// the setup function runs once when you press reset or power the board
void setup() {
  Serial.swap(1);
  Serial.begin(9600);
  Serial.println("Combat Robot Controller Initialized");
  Serial.println("-------------------------------");
  
  led.begin();

  steer_channel.begin();
  drive_channel.begin();
  // lift_channel.begin();
  channel_4.begin();

  attachInterrupt(digitalPinToInterrupt(channel_1_pin), []() { steer_channel.channel_pin_change(); }, CHANGE);
  attachInterrupt(digitalPinToInterrupt(channel_2_pin), []() { drive_channel.channel_pin_change(); }, CHANGE);
  // attachInterrupt(digitalPinToInterrupt(channel_3_pin), []() { lift_channel.channel_pin_change(); }, CHANGE);
  attachInterrupt(digitalPinToInterrupt(channel_4_pin), []() { channel_4.channel_pin_change(); }, CHANGE);
  
  left_motor.begin(false);
  right_motor.begin(true);
  // lift_motor.begin(false);
  
  self_righter.attach(servo_pin, 500, 2500);
  
}



// the loop function runs over and over again forever
void loop() {
  if (steer_channel.data_valid() and drive_channel.data_valid() ) {
    led.green();
    int left_speed =  drive_channel.read_channel() + steer_channel.read_channel();
    int right_speed = drive_channel.read_channel() - steer_channel.read_channel();
    // int lift_speed = lift_channel.read_channel();


    // Serial.println("Left: ");
    // Serial.println(left_speed);
    // Serial.println("Right: ");
    // Serial.println(right_speed);
    // Serial.println("Lift: ");
    // Serial.println(lift_speed);


    left_motor.set_speed(-left_speed);
    right_motor.set_speed(-right_speed);
    // lift_motor.set_speed(lift_speed);

    int servo_angle = map(channel_4.read_channel(), 0, 255, 35, 135);
    // Serial.print("servo: ");
    // Serial.print(servo_angle);

    servo_angle = constrain(servo_angle, 35, 135);
// +    Serial.println("servo: ");
    // Serial.print(servo_angle);

    self_righter.write(servo_angle);

    Serial.println("----");


  } else {
    // self_righter.write(35); in
    // self_righter.write(135); out
    self_righter.write(90);

    led.red();

    // left_motor.set_speed(500);
    left_motor.stop();
    right_motor.stop();
    // lift_motor.stop();

    Serial.println("Stop: ");

    Serial.println("----");

  }
}