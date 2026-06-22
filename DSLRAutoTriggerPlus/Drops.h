void DoASizedDrop(DropSize dropSize) {

	int dropSizeInt = (int)dropSize;
	int delayMS = dropDelays[dropSizeInt];

	Turn(solenoid,ON);
	delay(delayMS);
	Turn(solenoid,OFF);

}

void RunDropperSequence() {

	ClearScreen();						// turn the screen off when shooting

	delay(cfg.delayBeforeShooting);		// wait then turn on the camera
	Turn(camera,ON);

	delay(cfg.delayBeforeDrops);		// wait before doing the first drop

	DoASizedDrop(cfg.dropOneSize);				// open the solenoid for the configured amount of time for the first drop

	if (cfg.useTwoDrops) {
		delay(cfg.delayBetweenDropSequence);	// wait for the next drop
		DoASizedDrop(cfg.dropTwoSize);				// open the solenoid for the configured amount of time for the second drop
	}

	delay(cfg.delayBeforeFlash);		// wait before firing the flash
	Turn(flash,ON);						// turn on the flash for the configured amount of time

	delay(FLASH_DURATION);
	Turn(flash,OFF);

	delay(cfg.delayAfterShooting);		// wait before turning off the camera
	Turn(camera,OFF);

	delay(UI_DELAY);
	updateScreen = true;
}

void ToggleDropperStream() {

	dropStreamIsRunning = !dropStreamIsRunning;

	if (dropStreamIsRunning) {
		lastDropTime = 0;		// fire the first drop immediately
		dropSequenceCount = 0;
	} else {
		Turn(solenoid, OFF);	// ensure solenoid is off when stream stops
		updateScreen = true;
	}
	ClearScreen();
}

void DoADrop() {

	DoASizedDrop(cfg.dropOneSize);				// open the solenoid for the configured amount of time for the first drop
	dropSequenceCount ++;
	PrintStringToOLED(2, F("Drop"), FontSize::large);
	PrintIntToOLED(3, dropSequenceCount, FontSize::large);

}


