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

Motor leftMotor(3, 7); // Motor pin 3, direction pin 7
Motor rightMotor(6, 8); // Motor pin 6, direction pin 8

void setup() {

  Serial.begin(115200);
  leftMotor.stop();
  rightMotor.stop();

}

void loop() {

  int ch2_raw_val = ppmReader.latestValidChannelValue(2, 1500);
  int ch4_raw_val = ppmReader.latestValidChannelValue(4, 1500);
  int ch6_raw_val = ppmReader.latestValidChannelValue(6, 1500);

  int ch2_filtered_val = round(ch2_raw_val/10.0) * 10;
  int ch4_filtered_val = round(ch4_raw_val/10.0) * 10;
  int ch6_filtered_val = round(ch6_raw_val/100.0) * 100;

  int ch2_pwm = constrain(map(ch2_filtered_val, 1000, 2000, -255, 255), -255, 255);
  int ch4_pwm = constrain(map(ch4_filtered_val, 1000, 2000, -255, 255), -255, 255);

  if (ch6_filtered_val == 1000) {
    if (Serial.available()) {

      char cmd = Serial.read();
      
      if (cmd == 'f') { //Move forward
        leftMotor.write(128);
        rightMotor.write(128);
      }else if (cmd == 'r') { //Turn right
        leftMotor.write(128);
        rightMotor.write(-128);
      }else if (cmd == 'l') { //Turn left
        leftMotor.write(-128);
        rightMotor.write(128);
      }else if (cmd == 's') { //Stop
        leftMotor.stop();
        rightMotor.stop();
      }else {
        Serial.println("Invalid command");
      }
    }
  } else {
    if (ch2_pwm != 0 || ch4_pwm != 0) {
      if (ch2_pwm > 0) {
        leftMotor.write(ch2_pwm);
        rightMotor.write(ch2_pwm);
      } else if (ch2_pwm < 0) {
        leftMotor.write(ch2_pwm);
        rightMotor.write(ch2_pwm);
      } else if (ch4_pwm > 0) {
        leftMotor.write(ch4_pwm);
        rightMotor.write(-ch4_pwm);
      } else if (ch4_pwm < 0) {
        leftMotor.write(-ch4_pwm);
        rightMotor.write(ch4_pwm);
      }
    } else {
      leftMotor.stop();
      rightMotor.stop();
    }
  }
}

