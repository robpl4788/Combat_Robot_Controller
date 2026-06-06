
#include "led.h"
#include "drivetrain.h"
#include "channel.h"

LED led;
DRIVETRAIN drivetrain;
const int channel_1_pin = 0;
const int channel_2_pin = 16;
// const int channel_4_pin = 15;


CHANNEL steer(channel_1_pin);
CHANNEL drive(channel_2_pin);
// CHANNEL channel_4(channel_4_pin);

// the setup function runs once when you press reset or power the board
void setup() {
  led.begin();
  drivetrain.begin();

  steer.begin();
  drive.begin(); 
  // channel_4.begin();

  attachInterrupt(digitalPinToInterrupt(channel_1_pin), []() { steer.channel_pin_change(); }, CHANGE);
  attachInterrupt(digitalPinToInterrupt(channel_2_pin), []() { drive.channel_pin_change(); }, CHANGE);
  // attachInterrupt(digitalPinToInterrupt(channel_4_pin), []() { channel_4.channel_pin_change(); }, CHANGE);
  Serial.swap(1);
  Serial.begin(9600);
  Serial.println("Combat Robot Controller Initialized");
  Serial.println("-------------------------------");
}



// the loop function runs over and over again forever
void loop() {
  if (steer.data_valid() and drive.data_valid() ) {
    led.green();
    int left =  drive.read_channel() + steer.read_channel();
    int right = drive.read_channel() - steer.read_channel();
    
    left = constrain(left, -255, 255);
    right = constrain(right, -255, 255);
    Serial.println("Left: ");
    Serial.println(left);
    Serial.println("Right: ");
    Serial.println(right);


    drivetrain.drive(left, right);
    Serial.println("----");


  } else {

    led.red();
    drivetrain.stop();
    Serial.println("Stop: ");

    Serial.println("----");

  }
}