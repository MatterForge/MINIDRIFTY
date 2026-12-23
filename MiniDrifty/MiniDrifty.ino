/* Mini Drifty */
// Battery (11.1V Lipo 45c 850mah)

//MPU-6050
#include<Wire.h>
const int Mpu=0x68;
const int gyrox=0x43; // ACCEL_XOUT_H

//MG90S Servo
#include <Servo.h>
Servo serv1;

//RX (Flysky FS-GT3B 3CH)
#define ch1 A1    // Steering Channel | Raw RX Input (~1000-2000)
#define ch2 A2    // Throttle Channel | Raw RX Input (~1000-2000)

//BTS7960 DC Motor Driver
#define lpwm 5      // Left PWM
#define rpwm 6      // Right PWM
#define len 7      // Left Enable
#define ren 8     // Right Enable
#define ris 4      // Not used: Pulled LOW
#define lis 3      // Not used: Pulled LOW

//Timeout Variable
byte x = 0; 

void setup() {
    pinMode(ch1, INPUT);
    pinMode(ch2, INPUT);
    digitalWrite(ris, LOW); // Not used: Pulled LOW
    digitalWrite(lis, LOW); // Not used: Pulled LOW
    pinMode(lpwm, OUTPUT);  // Set All BTS Pins to OUTPUT
    pinMode(rpwm, OUTPUT);
    pinMode(len, OUTPUT);
    pinMode(ren, OUTPUT);
    pinMode(ris, OUTPUT);
    pinMode(lis, OUTPUT);

    //MPU-6050 Startup
    Wire.begin();
    Wire.setClock(400000);
    delay(100);
    Wire.setWireTimeout(3000, true); // Timeout Handler
    Wire.beginTransmission(Mpu);
    Wire.write(0x6B);  // PWR_MGMT_1 register
    Wire.write(0);     // set to zero (wakes up the MPU-6050)
    Wire.endTransmission();
    delay(100);

    serv1.attach(9);
    serv1.writeMicroseconds(1200);
    //Serial.begin(115200);
}

void loop() {
    int steerAngle = pulseIn(ch1, HIGH); // Steering
    int throttleVal = pulseIn(ch2, HIGH); // Throttle
    int carDirection = map(throttleVal,1940,1040,-250,250);
    //Serial.print("Car Direction: ");Serial.print(carDirection);
    //Serial.print("CH1: ");Serial.println(distance);

    if (carDirection > 0) {
      digitalWrite(ren, HIGH);
      digitalWrite(len, HIGH);
      analogWrite(lpwm, carDirection);
      analogWrite(rpwm, 0);
    }
    else if (carDirection < 0) {
      digitalWrite(ren, HIGH);
      digitalWrite(len, HIGH);
      analogWrite(lpwm, 0);
      analogWrite(rpwm, abs(carDirection));
    }

    Wire.beginTransmission(Mpu);
    Wire.write(gyrox);  // starting with register 0x43 (GYRO_XOUT_H)
    Wire.endTransmission(false);
    Wire.requestFrom(Mpu,2,true);  // request a total of 2 registers
    int16_t GyX=(int16_t)(Wire.read()<<8|Wire.read()); // 0x43 (GYRO_XOUT_H) & 0x44 (GYRO_XOUT_L)
    int16_t GyXSmoothed = map(GyX,40000,-40000,500,-500);

    //Gyro Anti-wobble for GyX value
    if (GyXSmoothed < -5) { steerAngle = (steerAngle - GyXSmoothed); }   
    else if (GyXSmoothed > 5) { steerAngle = (steerAngle - GyXSmoothed); }
    //Serial.print(" | GyX = "); Serial.print(GyX);
    //Serial.print(" | GyXSmoothed = "); Serial.println(GyXSmoothed);

    serv1.writeMicroseconds(steerAngle);

    Wire.clearWireTimeoutFlag();
}
