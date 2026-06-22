void RunWatcherSequence() {

	bool isArmed = false;
	bool isTriggered = false;
	bool isCancelled = false;

	ClearScreen();					// turn the screen off when shooting

	PrintStringToOLED(2, F("WAITING"));
	PrintStringToOLED(3, F("FOR"));
	PrintStringToOLED(4, F("LIGHT"));

	// system is armed - now wait for it to be triggered - no delays on this bit
	while (isTriggered == false && isCancelled == false) {

	 	int detected = analogRead(ANALOG_PIN);				// read Laser sensor
		if (detected > lightCalibrationLevel) {
			isTriggered = true;
		} else {
			if (IsButtonPressed()) {
				isCancelled = true;										// user can cancel sequence using the same button as to start
			}
		}
		yield();
	}

	if (isCancelled) {
		Turn(camera,OFF);
		updateScreen = true;
		return;
	}

	Turn(camera,ON);
	delay(CAMERA_DURATION);											// keep camera trigger pin high long enough to trigger camera
	Turn(camera,OFF);

	delay(UI_DELAY);														// keeps the system in a pause mode to avoid false triggers
	updateScreen = true;
}

void RunLightLevelCalibration() {

	debugln("Running light level calibration");
	ClearScreen();													// want the screen off when shooting

	bool isCancelled = false;
	PrintStringToOLED(3, F("Calibrate Light"));

	int calibrationCount = 0;
	lightCalibrationLevel = 0;
	// getting ready
	while (isCancelled == false && calibrationCount < 10000) {

		if (IsButtonPressed()) {
			isCancelled = true;
		}

	 	int detected = analogRead(ANALOG_PIN);				// read Laser sensor
	 	if (lightCalibrationLevel == 0 ||(detected < lightCalibrationLevel)) {
			lightCalibrationLevel = detected;
	 	}

		calibrationCount++;
		yield();
	}
	lightCalibrationLevel += 80;

	ClearScreen();													// want the screen off when shooting
	updateScreen = true;
}

