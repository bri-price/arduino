void TestCamera() {
	Turn(camera,(cameraTestIsRunning ? OFF: ON));
	cameraTestIsRunning = !cameraTestIsRunning;
}

void TestSolenoid() {
	Turn(solenoid,(solenoidTestIsRunning ? OFF: ON));
	solenoidTestIsRunning = !solenoidTestIsRunning;
}

void TestDropSize() {

	if (solenoidTestIsRunning) {
		Turn(solenoid, OFF);
		solenoidTestIsRunning = false;
		delay(2000);
	}

	dropTestIsRunning = true;

	DoASizedDrop(cfg.dropOneSize);				// open the solenoid for the configured amount of time for the first drop

	if (cfg.useTwoDrops) {
		delay(cfg.delayBetweenDropSequence);	// wait for the next drop
		DoASizedDrop(cfg.dropTwoSize);		// open the solenoid for the configured amount of time for the second drop
	}

	dropTestIsRunning = false;
}

void TestFlash() {
	Turn(flash,ON);
	delay(FLASH_DURATION);	// keep flash trigger pin high long enough to trigger flash
	Turn(flash,OFF);
}

void TestRingFlash() {

	if (cfg.triggerMode == ringSectionWhite || cfg.triggerMode == ringSectionHSV) {
		whiteOnly = cfg.triggerMode == ringSectionWhite;
		ringSectionTestIsRunning = !ringSectionTestIsRunning;
	} else {
		whiteOnly = cfg.triggerMode == ringFlashWhite;
		Turn(ringflash,(ringTestIsRunning ? OFF : ON));
		ringTestIsRunning = !ringTestIsRunning;
	}
}

void TestRingSection() {

	testLoop++;
	if (testLoop > 4) {
		testLoop = 0;
		testSection++;
		if (testSection > ringSectionVals[cfg.ringSections]) {
			testSection = 1;
		}
		LightRingSection(testSection);
	}
	delay(UI_DELAY);
}
