#pragma once

// Prototypes for the OLED print helpers.
//
// The default argument (FontSize size = FontSize::medium) is declared HERE,
// in one place, so it is visible at every call site. The definitions in
// DSLRAutoTriggerPlus.ino must NOT repeat the default value, otherwise the
// Arduino auto-generated prototypes clash with it
// ("default argument given for parameter ...").
//
// Requires FontSize (Enums.h) and String (Arduino core) to be available,
// so this header is included after Enums.h.

void PrintToOLED(int col, int row, int ival, FontSize size = FontSize::medium);
void PrintOnOffToOLED(int row, bool bval, FontSize size = FontSize::medium);
void PrintYesNoToOLED(int row, bool bval, FontSize size = FontSize::medium);
void PrintStringToOLED(int row, String message, FontSize size = FontSize::medium);
void PrintIntToOLED(int row, int ival, FontSize size = FontSize::medium);
void PrintIntStringToOLED(int row, int ival, String extra, FontSize size = FontSize::medium);
void PrintStringIntToOLED(int row, String extra, int ival, FontSize size = FontSize::medium);
void PrintCharsToOLED(int row, const char * message, FontSize size = FontSize::medium);
void PrintToOLEDFullLine(int row, String message, FontSize size = FontSize::medium);
void PrintCharsToOLEDFullLine(int col, int row, const char * message, FontSize size = FontSize::medium);
void PrintToOLEDPosition(int col, int row, String message, FontSize size = FontSize::medium);
