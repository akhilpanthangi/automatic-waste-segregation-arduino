#include <Servo.h>
#include <CheapStepper.h>

// ---- Pin Definitions ----
#define IR_SENSOR 5
#define PROXI 6
#define BUZZER 12
#define redled 2
#define yellowled 3
#define greenled 4
#define POT_PIN A0   // Rain / Moisture sensor analog pin

Servo servoMotor;
CheapStepper stepper(8, 9, 10, 11); // Stepper motor pins

void setup() {
  Serial.begin(9600);

  pinMode(IR_SENSOR, INPUT);
  pinMode(PROXI, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
  pinMode(POT_PIN, INPUT);
  pinMode(redled, OUTPUT);
  pinMode(yellowled, OUTPUT);
  pinMode(greenled, OUTPUT);

  servoMotor.attach(7);
  servoMotor.write(120); // Closed position initially

  stepper.setRpm(15); // Reliable medium speed

  Serial.println("Waste Segregation System Ready");
}

void loop() {
  int irValue = digitalRead(IR_SENSOR);
  int proxiValue = digitalRead(PROXI);
  int rainValue = analogRead(POT_PIN);

  Serial.print("IR: "); Serial.print(irValue);
  Serial.print(" | Rain: "); Serial.print(rainValue);
  Serial.print(" | Proximity: "); Serial.println(proxiValue);

  if (irValue == 0) {
    Serial.println("Object Detected!");
    tone(BUZZER, 1000, 200);

    if (rainValue < 500) {
      Serial.println("Wet Waste Detected");
      digitalWrite(yellowled, HIGH);
      stepper.moveDegreesCW(240);
      servoMotor.write(0);
      delay(2000);
      stepper.moveDegreesCCW(240);
      servoMotor.write(120);
      digitalWrite(yellowled, LOW);
    } else {
      Serial.println("Dry Waste Detected");
      digitalWrite(redled, HIGH);
      servoMotor.write(0);
      delay(2000);
      servoMotor.write(120);
      digitalWrite(redled, LOW);
    }
  } else {
    Serial.println("No Waste Detected");
  }

  if (proxiValue == 0) {
    Serial.println("Metal Waste Detected!");
    tone(BUZZER, 2000, 800);
    digitalWrite(greenled, HIGH);
    stepper.moveDegreesCW(120);
    servoMotor.write(0);
    delay(2000);
    stepper.moveDegreesCCW(120);
    digitalWrite(greenled, LOW);
    servoMotor.write(120);
  }

  delay(200);
}
