#include <ES32D26.h>

ES32D26 board;

void setup() {

  Serial.begin(115200);

  board.begin();
}

void loop() {

  if (board.readDI(1))
    board.relayOn(1);
  else
    board.relayOff(1);

  delay(100);
}