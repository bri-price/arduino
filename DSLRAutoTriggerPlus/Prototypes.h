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

int GetBatteryPercent(float v);
void ReadBatteryLevel();

void DoASizedDrop(DropSize dropSize);
void RunDropperSequence();
void ToggleDropperStream();
void DoADrop();

void RunLaserSequence();
void RunLaserAlignment();


void RunWatcherSequence();
void RunLightLevelCalibration();

void RunListenerSequence();
void RunMicrophoneCalibration();
void ShowMicrophoneOutput();

uint16_t NormaliseIntVal16(uint16_t v, uint16_t stepamount, uint16_t minimum, uint16_t maximum, bool loopValues, int direction);

uint8_t NormaliseIntVal8(uint8_t v, uint8_t stepamount, uint8_t minimum, uint8_t maximum, bool loopValues, int direction);

void Turn(Device device, int onOff);
bool DelayWithCancel(int delayMS);

void TestCamera();
void TestSolenoid();
void TestDropSize();
void TestFlash();
void TestRingFlash();
void TestRingSection();

int32_t GetPixelColour();
void PrepareRing();
void LightRingSection(int section);
void LightRingAll();
void LightRingOff();
void UpdateNumLEDs();
void RunRingSectionsSequence();
void RunRingSequence();

void InitOLED();
void ClearScreen();
void ResetOLED();
void TurnOLEDPowerSaveOff();
void ResetSleepTime();
void TurnOLEDPowerSaveOn();
void PrintOnOffToOLED(int row, bool bval, FontSize size);
void PrintYesNoToOLED(int row, bool bval, FontSize size);
void PrintStringToOLED(int row, String message, FontSize size);
void PrintIntToOLED(int row, int ival, FontSize size);
void PrintIntStringToOLED(int row, int ival, String extra, FontSize size);
void PrintStringIntToOLED(int row, String extra, int ival, FontSize size);
void PrintCharsToOLED(int row, const char * message, FontSize size);
void PrintToOLEDPosition(int col, int row, String message, FontSize size);
void PrintToOLEDFullLine(int row, String message, FontSize size);

void DrawMenuItem();
bool MenuItemIsValid();
void NextMenuItem(int menuDirection);

void InitConfigFromPreferences();
void SaveConfigToPreferences();
void UpdateCurrentConfigValue(int direction);

