// for ESP32
// #include "../../config/pinConfig.h"
// #include <interface/connection/RS485.h>

// for Arduino Nano
#include <RS485.h>
#include <SoftwareSerial.h>
#include "pinConfig.h"
#include <ArduinoSTL.h>
SoftwareSerial Serial2(PinConfig::RS485_RX_PIN, PinConfig::RS485_TX_PIN);

#define WAIT_TIME_US 200 // 送受信の切り替え待ち時間（マイクロ秒）

void RS485::init()
{
  // for ESP32
  // Serial2.begin(9600, SERIAL_8N1, 32, 33); // RX(RO), TX(DI)
  // pinMode(PinConfig::RS485_RE_DE_PIN, OUTPUT);

  // for Arduino Nano
  Serial2.begin(9600); // RX(RO), TX(DI)
  pinMode(PinConfig::RS485_RE_DE_PIN, OUTPUT);
  digitalWrite(PinConfig::RS485_RE_DE_PIN, LOW); // 受信モード
}

// メッセージを送信する
void RS485::sendMessage(const char *message)
{
  setTransmitMode();
  delayMicroseconds(WAIT_TIME_US);
  Serial2.println(message);
  // 送信完了を待つ
  Serial2.flush();
  delayMicroseconds(WAIT_TIME_US);
  setReceiveMode();
  delayMicroseconds(WAIT_TIME_US);
}

// 受信を行う
char *RS485::receiveMessage()
{

  static char buffer[256] = "";
  static int index = 0;

  while (Serial2.available())
  {
    char c = Serial2.read();

    if (c == '\0')
      continue;

    if (index == 0 && c != '<')
    {
      // メッセージの開始が見つかるまで無視
      continue;
    }

    if (index < 255)
    {
      buffer[index] = c;
      index++;
    }
    if (c == '>')
    {
      buffer[index] = '\0';
      char *result = buffer;
      index = 0;
      return result;
    }
  }

  return NULL;
}

// 送信モードにセットする
void RS485::setTransmitMode()
{
  digitalWrite(PinConfig::RS485_RE_DE_PIN, HIGH); // 送信モード
}

// 受信モードにセットする
void RS485::setReceiveMode()
{
  digitalWrite(PinConfig::RS485_RE_DE_PIN, LOW); // 受信モード
}

// カンマで文字列を分割する関数
std::vector<String> RS485::splitComma(const char *str)
{
  std::vector<String> result;
  String s = String(str);

  s.replace("<", "");
  s.replace(">", "");

  int start = 0;
  while (true)
  {
    int idx = s.indexOf(',', start);
    if (idx == -1)
    {
      result.push_back(s.substring(start));
      break;
    }
    result.push_back(s.substring(start, idx));
    start = idx + 1;
  }

  return result;
}