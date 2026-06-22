void RunLaserSequence() {

	delay(cfg.delayBeforeShooting);		// wait before startig

	bool isArmed = false;
	bool isTriggered = false;
	bool isCancelled = false;

	PrintStringToOLED(3, F("Align laser"));
	Turn(laser,ON);

	// wait for laser to be aligned or user to cancel
	while (isArmed == false && isCancelled == false) {

		if (IsButtonPressed()) {
			isCancelled = true;
		} else {

		 	int detected = digitalRead(LASER_DETECT_PIN);				// read Laser sensor
			if (detected == HIGH) {
				isArmed = true;
			} else {
				delay(UI_DELAY);
			}
		}
	}

	if (isCancelled) {
		updateScreen = true;
		Turn(laser,OFF);
		return;
	}

	PrintStringToOLED(4, F("Laser aligned"));
	delay(UI_LONG_DELAY);

	ClearScreen();					// turn the screen off when shooting

	if (cfg.triggerMode == laserTriggersFlash) {
		Turn(camera,ON);
	}

	// system is armed - now wait for it to be triggered - no delays on this bit
	while (isTriggered == false && isCancelled == false) {

	 	int detected = digitalRead(LASER_DETECT_PIN);				// read Laser sensor
		if (detected == LOW) {
			isTriggered = true;
		} else {
			if (IsButtonPressed()) {
				isCancelled = true;										// user can cancel sequence using the same button as to start
			}
		}
		yield();
	}

	Turn(laser,OFF);

	if (isCancelled) {
		Turn(camera,OFF);
		updateScreen = true;
		return;
	}

	if (cfg.delayAfterLaser > 0) {
		delay(cfg.delayAfterLaser);											// wait the flash delay time to trigger flash
	}

	if (cfg.triggerMode == laserTriggersFlash) {

		Turn(flash,ON);
		delay(FLASH_DURATION);											// keep flash trigger pin high long enough to trigger flash
		Turn(flash,OFF);

		delay(cfg.delayAfterShooting);										// wait the flash delay time to trigger flash
		Turn(camera,OFF);

	} else {

		Turn(camera,ON);
		delay(CAMERA_DURATION);											// keep camera trigger pin high long enough to trigger camera
		Turn(camera,OFF);
	}


	delay(UI_DELAY);														// keeps the system in a pause mode to avoid false triggers
	updateScreen = true;
}

void RunLaserAlignment() {

	ClearScreen();													// want the screen off when shooting

	bool isCancelled = false;
	PrintStringToOLED(3, F("Align laser"));

	Turn(laser,ON);

	// getting ready
	while (isCancelled == false) {

		if (IsButtonPressed()) {
			isCancelled = true;
		}
		
	 	int detected = digitalRead(LASER_DETECT_PIN);				// read Laser sensor
		if (detected == HIGH) {
			PrintStringToOLED(4, F("Laser aligned"));
		} else {
			PrintStringToOLED(4, F(" -------------  "));
		}

		if (isCancelled == false) {
			delay(UI_DELAY);
		}
	}

	Turn(laser,OFF);
	ClearScreen();													// want the screen off when shooting
	updateScreen = true;
}

