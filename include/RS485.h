#pragma once

#include <Arduino.h>
#include <vector>

class RS485
{
public:
  void init();
  void sendMessage(const char *message);
  char *receiveMessage();
  static std::vector<String> splitComma(const char *str);

private:
  void setTransmitMode();
  void setReceiveMode();
};
