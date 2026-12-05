/* Code to show how to set up a DC motor's direction and speed, 
using L298N */

const int ENA = 5;
const int IN1 = 11;
const int IN2 = 10;


void setup()
{
    Serial.begin(9600);
    // for motor A
    pinMode(ENA, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
}

void loop()
{
    // set up motor A to rotate in direction 1
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    Serial.println("Setting up motor A to rotate in direction 1");

    // turn motor ...    
    analogWrite(ENA, 255);
    Serial.println("running motor A at 100% speed");
    Serial.println("and then waiting for 3 sec before slowing");
    delay(3000);
    analogWrite(ENA, 125);
    Serial.println("running motor A at 50% speed");
    Serial.println("and then waiting for 3 sec before stopping");
    delay(3000);
    analogWrite(ENA, 0);
    Serial.println("running motor A at 0% speed");
    Serial.println("and then waiting for 3 sec..");
    delay(3000);
    
    // set up motor A to rotate in direction 2
    Serial.println("Setting up motor A to rotate in direction 2");
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);

    // turn motor ...    
    analogWrite(ENA, 255);
    Serial.println("running motor A at 100% speed, direction 2");
    Serial.println("and then waiting for 3 sec before slowing");
    delay(3000);
    analogWrite(ENA, 125);
    Serial.println("running motor A at 50% speed, direction 2");
    Serial.println("and then waiting for 3 sec before stopping");
    delay(3000);
    analogWrite(ENA, 0);
    Serial.println("running motor A at 0% speed, direction 2");
    Serial.println("and then waiting for 3 sec..");
    delay(3000);
}
