// C++ code
//
#include <Servo.h>
Servo arm, latch;
const int BUTTON = 2, BTN_LED = 9, BUZZER = 8;
const int ARM_PIN = 5, LATCH_PIN = 6;

const int ARM_HOLD = 0, ARM_RELEASE = 70;
const int LATCH_CLOSE = 0, LATCH_OPEN = 180;

const unsigned long LATCH_DELAY = 400;
const unsigned long TIME_RESET = 7000;
const unsigned long LATCH_LOWER = 10; //current speed to lower down.... needs testing, might change?

enum State { IDLE, FALLEN };
State state = IDLE;
unsigned long pressTime = 0, lastTick = 0, lastMove = 0;
int currLatPos = LATCH_CLOSE;

void setup()
{
  pinMode(BUTTON, INPUT_PULLUP); //pressed = low
  pinMode(BTN_LED, OUTPUT);
  arm.attach(ARM_PIN); // attach arm object to arm_pin
  latch.attach(LATCH_PIN); //attach latch object to latch_pin
  arm.write(ARM_HOLD); //move arm servo
  latch.write(LATCH_CLOSE); //close the latch one
}

void loop()
{
  unsigned long now = millis();
  switch (state){
    case IDLE: {
      digitalWrite(BTN_LED, LOW); // led stays on (active-low wiring)
      
      if(now - lastTick > 1200){ //heartbeat
        tone(BUZZER, 200, 60);
        lastTick = now;
      }
      
      if(digitalRead(BUTTON) == LOW){
        noTone(BUZZER); //goes silent. #pin drop
        digitalWrite(BTN_LED, HIGH); //turn off red light for warning, stop pulsing
        arm.write(ARM_RELEASE);
        pressTime = now;
        lastMove = now;
        state = FALLEN;
      }
      break;
    }
    case FALLEN: {
      if (now - pressTime > LATCH_DELAY){
        if(currLatPos < LATCH_OPEN && now - lastMove > LATCH_LOWER){
        	currLatPos++; //incrementing position, gradually after latch delay
        	latch.write(currLatPos); //move
        	lastMove = now; //
        }
      }
      if (now - pressTime > TIME_RESET) { //reset for next user
        arm.write(ARM_HOLD);
        for(int pos = currLatPos; pos >= LATCH_CLOSE; pos--){ //this should smooth reel the char back, but will see
          latch.write(pos);
          delay(15); //short block for reset, needs testing
        }
        currLatPos = LATCH_CLOSE;
        lastTick = now;
        state = IDLE;
      }
      break;
    }
  }
}