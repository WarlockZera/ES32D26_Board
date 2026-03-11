#ifndef ES32D26_H
#define ES32D26_H

#include <Arduino.h>

class ES32D26 {

public:
  void begin();

  /* DIGITAL INPUT */

  uint8_t readDI();
  bool readDI(int ch);

  /* RELAYS */

  void relayOn(int ch);
  void relayOff(int ch);
  void relayWrite(int ch, bool state);

  /* ANALOG INPUT */

  int readAI(int ch);

  /* ANALOG OUTPUT */

  void writeAO(int ch, int value);

private:
  uint8_t relayState = 0;

  uint8_t readInputs();
  void sendRelays(uint8_t value);
};

#endif