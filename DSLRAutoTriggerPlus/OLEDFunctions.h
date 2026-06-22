void InitOLED() {

	u8x8.begin();
  u8x8.setPowerSave(0);	
	PrintStringToOLED(1, F("AUTO CAM 1.2"), FontSize::small);
}

void ClearScreen() {
	u8x8.clearDisplay();
}

void ResetOLED() {
	ClearScreen();
	PrintStringToOLED(1, F("AUTO CAM 1.2"), FontSize::small);
}



void TurnOLEDPowerSaveOff() {
	screenInPowerSave = false;
	u8x8.setPowerSave(0);
}

void ResetSleepTime() {
	sleepTime = millis() + SLEEP_TIME;
}

void TurnOLEDPowerSaveOn() {
	screenInPowerSave = true;
	u8x8.setPowerSave(1);
}

void PrintOnOffToOLED(int row, bool bval, FontSize size) {
	String s = bval ? "On" : "Off";
	PrintToOLEDFullLine(row, s, size);
}

void PrintYesNoToOLED(int row, bool bval, FontSize size) {
	String s = bval ? "Yes" : "No";
	PrintToOLEDFullLine(row, s, size);
}

void PrintStringToOLED(int row, String message, FontSize size) {
	PrintToOLEDFullLine(row, message, size);
}

void PrintIntToOLED(int row, int ival, FontSize size) {
	String s = String(ival);
	PrintToOLEDFullLine(row, s, size);
}

void PrintIntStringToOLED(int row, int ival, String extra, FontSize size) {
	String s = String(ival) + extra;
	PrintToOLEDFullLine(row, s, size);
}

void PrintStringIntToOLED(int row, String extra, int ival, FontSize size) {
	String s = extra + String(ival);
	PrintToOLEDFullLine(row, s, size);
}

void PrintCharsToOLED(int row, const char * message, FontSize size) {
	String s = String(message);
	PrintToOLEDFullLine(row, s, size);
}

void PrintToOLEDPosition(int col, int row, String message, FontSize size) {

	int actualRow = row - 1;
	switch (size) {
		case FontSize::small:
			u8x8.setFont(FONT_SMALL);
			actualRow *= FONT_ROWS_SMALL;
			break;
		case FontSize::medium:
			u8x8.setFont(FONT_NORMAL);
			actualRow *= FONT_ROWS_MEDIUM;
			break;
		case FontSize::large:
			u8x8.setFont(FONT_LARGE);
			actualRow *= FONT_ROWS_LARGE;
			break;
	}

	const char *chars = message.c_str();
	u8x8.drawString(col, actualRow, chars);
}

void PrintToOLEDFullLine(int row, String message, FontSize size) {
	String blank = "                ";
	int len = 16;
	if (size == FontSize::large) {
		blank = "        ";
		len = 8;
	}

	int charsAvailable = len - message.length();
	if (charsAvailable < 0) {
		charsAvailable = 0;
	}
	int startChar = charsAvailable / 2;
	for (int i = 0; i < message.length() && i < len; i++) {
		blank.setCharAt(i + startChar, message.charAt(i));
	}
	const char *chars = blank.c_str();
	int actualRow = row - 1;
	switch (size) {
		case FontSize::small:
			u8x8.setFont(FONT_SMALL);
			actualRow *= FONT_ROWS_SMALL;
			break;
		case FontSize::medium:
			u8x8.setFont(FONT_NORMAL);
			actualRow *= FONT_ROWS_MEDIUM;
			break;
		case FontSize::large:
			u8x8.setFont(FONT_LARGE);
			actualRow *= FONT_ROWS_LARGE;
			break;
	}
	u8x8.drawString(0, actualRow, chars);
}