#include "ES32D26.h"

/* RELAYS 74HC595 */

#define CLOCK_595 22
#define LATCH_595 23
#define DATA_595 12
#define OE_595 13

/* INPUTS 74HC165 */

#define LOAD_165 0
#define CLK_165 2
#define DATA165 15

/* ANALOG */

int aiPins[8] = {14, 33, 27, 32, 34, 39, 35, 36};
int aoPins[2] = {25, 26};

/* BEGIN */

void ES32D26::begin() {

  pinMode(CLOCK_595, OUTPUT);
  pinMode(LATCH_595, OUTPUT);
  pinMode(DATA_595, OUTPUT);
  pinMode(OE_595, OUTPUT);

  pinMode(LOAD_165, OUTPUT);
  pinMode(CLK_165, OUTPUT);
  pinMode(DATA165, INPUT);

  digitalWrite(OE_595, LOW);
}

/* DIGITAL INPUT */

uint8_t ES32D26::readInputs() {

  uint8_t temp = 0;

  digitalWrite(LOAD_165, LOW);
  digitalWrite(LOAD_165, HIGH);

  for (int i = 0; i < 8; i++) {

    temp <<= 1;

    digitalWrite(CLK_165, LOW);

    if (digitalRead(DATA165) == 0)
      temp |= 1;

    digitalWrite(CLK_165, HIGH);
  }

  return temp;
}

uint8_t ES32D26::readDI() { return readInputs(); }

bool ES32D26::readDI(int ch) {

  uint8_t v = readInputs();

  return bitRead(v, ch - 1);
}

/* RELAYS */

void ES32D26::sendRelays(uint8_t value) {

  for (int i = 0; i < 8; i++) {

    if (value & 0x80)
      digitalWrite(DATA_595, HIGH);
    else
      digitalWrite(DATA_595, LOW);

    value <<= 1;

    digitalWrite(CLOCK_595, LOW);
    digitalWrite(CLOCK_595, HIGH);
  }

  digitalWrite(LATCH_595, LOW);
  digitalWrite(LATCH_595, HIGH);
}

void ES32D26::relayOn(int ch) {

  bitSet(relayState, ch - 1);
  sendRelays(relayState);
}

void ES32D26::relayOff(int ch) {

  bitClear(relayState, ch - 1);
  sendRelays(relayState);
}

void ES32D26::relayWrite(int ch, bool state) {

  if (state)
    relayOn(ch);
  else
    relayOff(ch);
}

/* ANALOG INPUT */

int ES32D26::readAI(int ch) { return analogRead(aiPins[ch - 1]); }

/* ANALOG OUTPUT */

void ES32D26::writeAO(int ch, int value) { dacWrite(aoPins[ch - 1], value); }