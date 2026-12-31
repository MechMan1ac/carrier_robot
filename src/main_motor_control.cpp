#include <Arduino.h>
#include <PPMReader.h>

const int interruptPin = 2; 
const int channelAmount = 10; 

PPMReader ppmReader(interruptPin, channelAmount);

class Motor {

  public:
    Motor(int pin, int dirPin) {
      _pin = pin;
      _dirPin = dirPin;

      pinMode(_pin, OUTPUT);
      pinMode(_dirPin, OUTPUT);
    }
    
    void write(int value) {
      if (value < 0) {
        digitalWrite(_dirPin, HIGH);
        value = -value;
      } else {
        digitalWrite(_dirPin, LOW);
      }

      analogWrite(_pin, value);
    }
    
    void stop() {
      analogWrite(_pin, 0);
    }

  private:
    int _pin;
    int _dirPin;

};

Motor leftMotor(3, 7); // Motor pwm_pin 3, direction pin 7
Motor rightMotor(6, 8); // Motor pwm_pin 6, direction pin 8

void setup() {

  // Initialize serial communication
  Serial.begin(115200);

  // Initialize motors to stop initially
  leftMotor.stop();
  rightMotor.stop();

}

void loop() {

  int ch2_raw_val = ppmReader.latestValidChannelValue(2, 1500); // Get raw value for channel 2
  int ch4_raw_val = ppmReader.latestValidChannelValue(4, 1500); // Get raw value for channel 4
  int ch6_raw_val = ppmReader.latestValidChannelValue(6, 1500); // Get raw value for channel 6

  int ch2_filtered_val = round(ch2_raw_val/10.0) * 10; // Round the raw value to the nearest 10
  int ch4_filtered_val = round(ch4_raw_val/10.0) * 10; // Round the raw value to the nearest 10
  int ch6_filtered_val = round(ch6_raw_val/100.0) * 100; // Round the raw value to the nearest 100

  int ch2_pwm = constrain(map(ch2_filtered_val, 1000, 2000, -255, 255), -255, 255); // Map the filtered value to PWM range
  int ch4_pwm = constrain(map(ch4_filtered_val, 1000, 2000, -255, 255), -255, 255); // Map the filtered value to PWM range

  if (ch6_filtered_val == 1000) { // Autonomous mode
    if (Serial.available()) {

      char cmd = Serial.read();
      
      if (cmd == 'f') { // Move forward
        leftMotor.write(-128);
        rightMotor.write(128);
      }else if (cmd == 'r') { // Turn right
        leftMotor.write(-128);
        rightMotor.write(-128);
      }else if (cmd == 'l') { // Turn left
        leftMotor.write(128);
        rightMotor.write(128);
      }else if (cmd == 's') { //Stop
        leftMotor.stop();
        rightMotor.stop();
      }else {
        Serial.println("Invalid command");
      }
    }
  } else { // Manual mode
    if (ch2_pwm != 0 || ch4_pwm != 0) {
      if (ch2_pwm > 0 && ch4_pwm == 0) { // Move forward
        leftMotor.write(-ch2_pwm);
        rightMotor.write(ch2_pwm);
      } else if (ch2_pwm < 0 && ch4_pwm == 0) { // Move backward
        leftMotor.write(-ch2_pwm);
        rightMotor.write(ch2_pwm);
      } else if (ch4_pwm > 0 && ch2_pwm == 0) { // Turn right
        leftMotor.write(-ch4_pwm);
        rightMotor.write(-ch4_pwm);
      } else if (ch4_pwm < 0 && ch2_pwm == 0) { // Turn left
        leftMotor.write(-ch4_pwm);
        rightMotor.write(-ch4_pwm);
      }
    } else { // No input from channels, stop the motors
      leftMotor.stop();
      rightMotor.stop();
    }
  }
}
