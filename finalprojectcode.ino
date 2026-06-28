#define trigPin 12
#define echoPin 11

// Motor A (existing)
#define ENA 9
#define IN1 8
#define IN2 7

// Motor B (new)
#define ENB 10
#define IN3 3
#define IN4 2

#define buzzer 6
#define switchPin 4  // Switch connected to Pin 4

void setup() {
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    pinMode(ENA, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);

    pinMode(ENB, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);

    pinMode(buzzer, OUTPUT);
    pinMode(switchPin, INPUT_PULLUP); // Enable internal pull-up resistor

    Serial.begin(9600);
}

void loop() {
    long duration;
    float distance;
    int switchState = digitalRead(switchPin); // Read switch state

    // Send a pulse to the ultrasonic sensor
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Read the echo response
    duration = pulseIn(echoPin, HIGH);
    distance = (duration * 0.0343) / 2; // Correct distance formula

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (switchState == LOW) { // Switch ON (Connected to GND)
        if (distance < 40) { // If obstacle detected
            // Stop both motors
            digitalWrite(IN1, LOW);
            digitalWrite(IN2, LOW);
            analogWrite(ENA, 0);

            digitalWrite(IN3, LOW);
            digitalWrite(IN4, LOW);
            analogWrite(ENB, 0);

            digitalWrite(buzzer, HIGH); // Buzzer ON (Alert)
            Serial.println("Obstacle detected! Braking...");
        } else {
            // Move both motors forward
            digitalWrite(IN1, LOW);
            digitalWrite(IN2, HIGH);
            analogWrite(ENA, 255);

            digitalWrite(IN3, HIGH);
            digitalWrite(IN4, LOW);
            analogWrite(ENB, 255);

            digitalWrite(buzzer, LOW); // Buzzer OFF
        }
    } else { // Switch OFF
        // Stop both motors
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        analogWrite(ENA, 0);

        digitalWrite(IN3, LOW);
        digitalWrite(IN4, LOW);
        analogWrite(ENB, 0);

        digitalWrite(buzzer, LOW); // Buzzer OFF
        Serial.println("Switch OFF - Motor Disabled");
    }

    delay(500);
}
