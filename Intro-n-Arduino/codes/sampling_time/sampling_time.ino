const int LED = LED_BUILTIN;
const unsigned long blinkTime = 100; //milliseconds
int LEDstate = LOW;

unsigned long previousTime;

void setup() {
  Serial.begin(9600);
  pinMode(LED,OUTPUT);

  previousTime = micros();
}

void loop() {  
  //toggle LED:
  LEDstate = !LEDstate;
  digitalWrite(LED,LEDstate);
  delay(blinkTime);
  // compute the time elapsed since last time clock time was recorded
  unsigned long currentTime = micros();
  unsigned long sampling_period = currentTime - previousTime;
  previousTime = currentTime;

  //print sampling period, delta t
  Serial.print("This sampling period (in microseconds) = ");
  Serial.println(sampling_period);
}