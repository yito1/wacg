

/*LIBRARIES*/ 

#include <AFMotor.h> 

 

 

/*MOTOR*/ 

AF_DCMotor motorPress(1); 

AF_DCMotor motorMix(2); 

AF_DCMotor pumpOne(3); 

AF_DCMotor pumpTwo(4); 

 

 

/*Analog/Digital I/O*/ 

const int buttonStop = A0; 

const int buttonStart = A1; 

const int sensorDirty = A4; 

const int sensorClean = A5; 

const int relay = 53; 

 

 

/*VARIABLES*/ 

int step = 0; 

unsigned long stepStart = 0; 

unsigned long now = 0; 

 

 

/*SETUP*/ 

void setup() { 

 

  Serial.begin(9600); 

 

  pumpOne.setSpeed(255); 

  pumpTwo.setSpeed(255); 

  motorMix.setSpeed(125); 

  motorPress.setSpeed(135); 

 

  pinMode(relay, OUTPUT); 

  pinMode(buttonStart, INPUT_PULLUP); 

  pinMode(buttonStop, INPUT_PULLUP); 

  pinMode(sensorDirty, INPUT);  

  pinMode(sensorClean, INPUT); 

 

  Serial.println("System Ready - Press START"); 

} 

 

/*IMPORTANT FUNCTIONS*/ 

void stopAll() { 

  motorPress.run(RELEASE); 

  motorMix.run(RELEASE); 

  pumpOne.run(RELEASE); 

  pumpTwo.run(RELEASE); 

  digitalWrite(relay, LOW); 

} 

 

void nextStep() { 

  stopAll(); 

  step++; 

  stepStart = now; 

} 

 

 

/*MAIN FUNCTION*/ 

void loop() { 

 

  now = millis(); 

 

  if (!digitalRead(buttonStop)) { 

    stopAll(); 

    step = 0; 

    Serial.println("EMERGENCY STOP\nPress START to restart."); 

    delay(300); 

    return; 

  } 

 

  if (step == 0 && !digitalRead(buttonStart)) { 

    step = 1; 

    stepStart = now; 

    Serial.println("PROCESS STARTED\nStep 1: Initial Turbidity Reading"); 

    delay(300); 

    return; 

  } 

 

  switch (step) { 

 

    case 1: { 

      int total = 0; 

      for(int i = 0; i < 5; i++){ 

        total += analogRead(sensorDirty); 

        delay(50); 

      } 

      int avgSensor = total / 5; 

      float v = avgSensor*(5.0 / 1023.0); 

 

      if (now - stepStart >= 5000) { 

        Serial.print("Reading: "); 

        Serial.println(v); 

        Serial.println("Step 2: Pumping Dirty Water"); 

        nextStep(); 

      } 

      break; 

    } 

 

    case 2: 

      pumpOne.run(FORWARD); 

      if (now - stepStart >= 60000) { 

        Serial.println("Step 3: Fast Mixing"); 

        nextStep(); 

      } 

      break; 

 

    case 3: 

      motorMix.run(FORWARD); 

      if (now - stepStart >= 15000) { 

        Serial.println("Step 4: Slow Mixing"); 

        motorMix.setSpeed(75); 

        nextStep(); 

      } 

      break; 

 

    case 4: 

      motorMix.run(FORWARD); 

      if (now - stepStart >= 15000) { 

        Serial.println("Step 5: Settling"); 

        nextStep(); 

      } 

      break; 

 

    case 5: 

      if (now - stepStart >= 200000) { 

        Serial.println("Step 6: Pressing Filter"); 

        nextStep(); 

      } 

      break; 

 

    case 6: 

      motorPress.run(FORWARD); 

      if (now - stepStart >= 15000) { 

        Serial.println("Step 7: Pump Clean Water"); 

        nextStep(); 

      } 

      break; 

 

    case 7: 

      digitalWrite(relay, HIGH); 

      if (now - stepStart >= 95000) { 

        Serial.println("Step 8: Final Turbidity Reading"); 

        nextStep(); 

      } 

      break; 

 

    case 8: { 

      total = 0; 

      for(int i = 0; i < 5; i++){ 

        total += analogRead(sensorClean); 

        delay(50); 

      } 

      int avgSensor = total / 5; 

      float v2 = avgSensor*(5.0 / 1023.0); 

 

      if (now - stepStart >= 5000) { 

        Serial.print("Final Reading: "); 

        Serial.println(v2); 

        Serial.println("PROCESS COMPLETE"); 

        stopAll(); 

        step = 0; 

      } 

      break; 

    } 

  } 

} 

