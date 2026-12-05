
const int ENA = 5;
const int IN1 = 11;
const int IN2 = 10;

const int ENB = 6;
const int IN3 = 9;
const int IN4 = 8;

enum Motor {
    motor_A, 
    motor_B
};

// choosen which motor this code will run. It will run only one, not both
Motor motor2run = motor_A;

void setup()
{
Serial.begin(9600);
    // for motor A
    pinMode(ENA, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);

    // Set motor direction
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);

        // for motor B
    pinMode(ENB, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);

    // Set motor direction
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
}

void loop()
{
    if (motor2run==motor_A){         
        // Gradually increase speed
        for (int pwm = 0; pwm <= 250; pwm += 15)
        {
            analogWrite(ENA, pwm);            
            Serial.print("pwm command (max 255)= ");
            Serial.println(pwm);
            delay(500);
        }
        // Gradually decrease speed: 
        for (int pwm = 255; pwm >= 100; pwm -= 15)
        {
            analogWrite(ENA, pwm);            
            Serial.print("pwm command (max 255)= ");
            Serial.println(pwm);
            delay(500);
        }
    }
    else {
        // do the same with motor B
                // Gradually increase speed
        for (int pwm = 0; pwm <= 250; pwm += 15)
        {
            analogWrite(ENB, pwm);            
            Serial.print("pwm command (max 255)= ");
            Serial.println(pwm);
            delay(500);
        }
        // Gradually decrease speed: 
        for (int pwm = 255; pwm >= 100; pwm -= 15)
        {
            analogWrite(ENB, pwm);            
            Serial.print("pwm command (max 255)= ");
            Serial.println(pwm);
            delay(500);        }
    }
}
