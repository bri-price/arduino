void RunListenerSequence() {

	delay(cfg.delayBeforeShooting);		// wait before startig

	bool isArmed = false;
	bool isTriggered = false;
	bool isCancelled = false;

	ClearScreen();					// turn the screen off when shooting

	if (cfg.triggerMode == soundTriggersFlash) {
		Turn(camera,ON);
	}

	// system is armed - now wait for it to be triggered - no delays on this bit
	while (isTriggered == false && isCancelled == false) {

	 	int detected = analogRead(ANALOG_PIN);				// read Laser sensor
		if (detected < soundCalibrationLevel) {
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

	if (cfg.delayAfterSound > 0) {
		delay(cfg.delayAfterSound);											// wait the flash delay time to trigger flash
	}
	
	if (cfg.triggerMode == soundTriggersFlash) {

		Turn(flash,ON);
		delay(FLASH_DURATION);											// keep flash trigger pin high long enough to trigger flash
		Turn(flash,OFF);

		delay(cfg.delayAfterShooting);										// wait the flash delay time to trigger flash
		Turn(camera,OFF);

	} else {	// soundTriggerCamera

		Turn(camera,ON);
		delay(CAMERA_DURATION);											// keep camera trigger pin high long enough to trigger camera
		Turn(camera,OFF);
	}

	delay(UI_DELAY);														// keeps the system in a pause mode to avoid false triggers
	updateScreen = true;
}

void RunMicrophoneCalibration() {

	ClearScreen();													// want the screen off when shooting

	bool isCancelled = false;
	PrintStringToOLED(3, F("Calibrate mic"));

	int calibrationCount = 0;
	soundCalibrationLevel = 0;
	// getting ready
	while (isCancelled == false && calibrationCount < 10000) {

		if (IsButtonPressed()) {
			isCancelled = true;
		}

	 	int detected = analogRead(ANALOG_PIN);				// read Laser sensor
	 	if (soundCalibrationLevel == 0) {
			soundCalibrationLevel = detected;
	 	} else {
	 		if (detected < soundCalibrationLevel) {
				soundCalibrationLevel = detected;
	 		}
	 	}

		calibrationCount++;
		yield();
	}
	soundCalibrationLevel -= 80;

	ClearScreen();													// want the screen off when shooting
	updateScreen = true;
}

void ShowMicrophoneOutput() {

	ClearScreen();													// want the screen off when shooting

	bool isCancelled = false;
	PrintStringToOLED(3, F("Debug mic"));

	// getting ready
	while (isCancelled == false) {

		if (IsButtonPressed()) {
			isCancelled = true;
		}
		
	 	int detected = analogRead(ANALOG_PIN);				// read Laser sensor
		PrintIntToOLED(5, detected);
		delay(SEQUENCE_DELAY);
	}

	ClearScreen();													// want the screen off when shooting
	updateScreen = true;
}
