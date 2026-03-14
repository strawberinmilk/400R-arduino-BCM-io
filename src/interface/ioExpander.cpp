#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MCP23X17.h>

#include "ioExpander.h"
#include "pinConfig.h"

namespace
{
  Adafruit_MCP23X17 mcp;
  volatile bool mcpInterruptFlag = false;

  // 割り込みハンドラ フラグをセットし次回呼び出されたiterate関数で処理する
  void handleMCPInterrupt()
  {
    mcpInterruptFlag = true;
  }

  // 処理関数 割り込みピンとキャプチャされた状態を受け取り、必要な処理を行う
  void processInterrupt(const uint16_t interruptMask, const uint16_t capturedStates)
  {
    Serial.print("Interrupt on pin: ");
    Serial.println(interruptMask);
    // const bool sw1Triggered = bitRead(interruptMask, PinConfig::MCP_PIN_SW1);
    // if (sw1Triggered)
    // {
    //   Serial.println("sw1");
    //   const bool sw1State = bitRead(capturedStates, PinConfig::MCP_PIN_SW1);
    //   mcp.digitalWrite(PinConfig::MCP_PIN_LED, sw1State ? HIGH : LOW);
    // }
    // const bool sw2Triggered = bitRead(interruptMask, PinConfig::MCP_PIN_SW2);
    // if (sw2Triggered)
    // {
    //   Serial.println("sw2");
    //   const bool sw2State = bitRead(capturedStates, PinConfig::MCP_PIN_SW2);
    //   Serial.println("sw2");
    //   (void)sw2State;
    // }
  }
}

void IoExpander::init()
{
  if (!mcp.begin_I2C(0x20))
  {
    Serial.println("MCP23017 not found!");
    while (true)
    {
      delay(10);
    }
  }
  Serial.println("MCP23017 initialized");

  mcp.pinMode(PinConfig::MCP_PIN_LED, OUTPUT);
  mcp.pinMode(PinConfig::MCP_PIN_SW1, INPUT_PULLUP);
  mcp.pinMode(PinConfig::MCP_PIN_SW2, INPUT_PULLUP);
  mcp.setupInterrupts(false, false, LOW);
  mcp.setupInterruptPin(PinConfig::MCP_PIN_SW1, CHANGE);
  mcp.setupInterruptPin(PinConfig::MCP_PIN_SW2, CHANGE);

  pinMode(PinConfig::MCP_INT_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PinConfig::MCP_INT_PIN), handleMCPInterrupt, FALLING);

  delay(1000);
}

void IoExpander::iterate()
{
  // TODO: 書き込み系はここで処理

  // 割り込みピンに変化がなければ終了
  if (!mcpInterruptFlag)
  {
    return;
  }

  noInterrupts();
  const bool pending = mcpInterruptFlag;
  mcpInterruptFlag = false;
  interrupts();

  if (!pending)
  {
    return;
  }

  const uint8_t interruptPin = mcp.getLastInterruptPin();
  const uint16_t capturedStates = mcp.getCapturedInterrupt();

  if (interruptPin == MCP23XXX_INT_ERR)
  {
    return;
  }

  // 割り込みが発生したピンのみをマスクとして処理
  Serial.print("Interrupt on pin: ");
  Serial.println(interruptPin);
  const uint16_t interruptMask = (1 << interruptPin);

  processInterrupt(interruptMask, capturedStates);
}

uint16_t IoExpander::bulkReadGPIO()
{
  return mcp.readGPIOAB();
}

void IoExpander::writeGPIO(byte pin, byte value)
{
  mcp.digitalWrite(pin, value);
}