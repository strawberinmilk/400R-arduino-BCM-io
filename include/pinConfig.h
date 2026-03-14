#pragma once

#include <stdint.h>

namespace PinConfig
{
  constexpr byte MCP_PIN_LED = 7;
  constexpr byte MCP_PIN_SW1 = 8;
  constexpr byte MCP_PIN_SW2 = 9;
  constexpr byte MCP_INT_PIN = 2;

  constexpr byte RS485_RE_DE_PIN = 11;
  constexpr byte RS485_RX_PIN = 12;
  constexpr byte RS485_TX_PIN = 10;

  // constexpr byte RS485_RE_DE_PIN = 7;
  // constexpr byte RS485_RX_PIN = 10;
  // constexpr byte RS485_TX_PIN = 11;

}
