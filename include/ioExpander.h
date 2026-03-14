#pragma once

// void ioExpanderInit();
// void ioExpanderIterate();
// uint16_t bulkReadGPIO();
// void writeGPIO(byte pin, byte value);

class IoExpander
{
public:
  static void init();
  static void iterate();
  static uint16_t bulkReadGPIO();
  static void writeGPIO(byte pin, byte value);
};