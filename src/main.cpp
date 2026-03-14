#include <Arduino.h>
#include <ioExpander.h>
#include "RS485.h"

RS485 rs485;
IoExpander ioExpander;

bool startsWith(const char *str, const char *prefix)
{
  return strncmp(str, prefix, strlen(prefix)) == 0;
}

void setup()
{
  delay(1000);
  Serial.begin(9600);
  Serial.println("SKYLINE 400R IO Setup complete");

  ioExpander.init();
  rs485.init();
  // digitalWrite(RE_DE, LOW); // 受信モード
}

void loop()
{
  ioExpander.iterate();

  char *incomingMessage = rs485.receiveMessage();
  if (incomingMessage != NULL)
  {
    if (startsWith(incomingMessage, "<02,POL>"))
    {
      // ポーリング要求に対してGPIOの状態を返す
      // Serial.println("Recv: " + String(incomingMessage));

      rs485.sendMessage(("<02,RES," + String(ioExpander.bulkReadGPIO()) + ">").c_str());
    }
    else if (startsWith(incomingMessage, "<02,IOSET,"))
    {
      // GPIO設定要求に対してGPIOの状態を変更する(要検証)
      std::vector<String> values = rs485.splitComma(incomingMessage);
      if (
          0 <= values[2].toInt() && values[2].toInt() <= 7)
      {
        ioExpander.writeGPIO(values[2].toInt(), values[3].toInt() == 1 ? HIGH : LOW);
        rs485.sendMessage("<02,RES,OK>");
      }
    }
  }
}
