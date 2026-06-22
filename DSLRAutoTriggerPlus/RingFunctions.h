const uint32_t pixelColours[] = { 
	pixels.Color(0, 0, 0), 
	pixels.Color(10, 10, 10), 
	pixels.Color(20, 20, 20), 
	pixels.Color(40, 40, 40), 
	pixels.Color(80, 80, 80),
	pixels.Color(150, 150, 150),
	pixels.Color(255, 255, 255)
};

int32_t GetPixelColour() {
	if (whiteOnly) {
		return pixelColours[cfg.ringBrightness];
	}
	int16_t hue16 = cfg.pixelHue * 256;
	return Adafruit_NeoPixel::ColorHSV(hue16, cfg.pixelSaturation, cfg.pixelValue);
}

void PrepareRing() {

	pixels.updateLength(cfg.ringTotalLEDs);
	pixels.updateType(NEO_GRB + NEO_KHZ800);
	pixels.begin();

}

void LightRingSection(int section) {

	pixelColour = GetPixelColour();
	int sections = ringSectionVals[cfg.ringSections];

	// if out of range, turn everything off
	if (section < 1 || section > sections) {
		for (int i = 0; i < cfg.ringTotalLEDs; i++) {
			pixels.setPixelColor(i, 0);
		}
    pixels.show();
    return;
	}

	section -= 1;
	
	int sectionStart = section * (cfg.ringTotalLEDs / sections);
	int sectionEnd = (section + 1) * (cfg.ringTotalLEDs / sections);
	if (cfg.ringLEDs > 0) {
		sectionEnd = sectionStart + cfg.ringLEDs;
	}
	for (int i = 0; i < cfg.ringTotalLEDs; i++) {
		if (i >= sectionStart && i < sectionEnd) {
			pixels.setPixelColor(i, pixelColour);
		} else {
			pixels.setPixelColor(i, 0);
		}
	}
  pixels.show();
}

void LightRingAll() {

	pixelColour = GetPixelColour();
	for (int i = 0; i < cfg.ringTotalLEDs; i++) {
		pixels.setPixelColor(i, pixelColour);
	}
    pixels.show();
}

void LightRingOff() {

	for (int i = 0; i < cfg.ringTotalLEDs; i++) {
		pixels.setPixelColor(i, pixelColours[0]);
	}
	pixels.show();
}

void UpdateNumLEDs() {
	int numSections = ringSectionVals[cfg.ringSections];
	maxLEDs = cfg.ringTotalLEDs / numSections;

	if (cfg.ringLEDs > maxLEDs) {
		cfg.ringLEDs = maxLEDs;
	}
}

void RunRingSectionsSequence() {

	ClearScreen();						// turn the screen off when shooting
	PrepareRing();
	int sections = ringSectionVals[cfg.ringSections];

	for (int section = 1; section <= sections; section ++) {

		if (waitingToCancel == true) {
			waitingToCancel = false;
			break;
		}
		LightRingSection(section);
		delay(cfg.delayBeforeShooting);		// wait then turn on the camera

		if (waitingToCancel == true) {
			waitingToCancel = false;
			break;
		}
		Turn(camera,ON);

		if (DelayWithCancel(cfg.shootDuration)) {
			debugln("Cancelled");
			break;
		}
		Turn(camera,OFF);
		delay(cfg.delayAfterShooting);		// wait then turn on the camera
	}
	
	Turn(ringflash,OFF);
	delay(UI_DELAY);

	updateScreen = true;	
}

void RunRingSequence() {

	ClearScreen();						// turn the screen off when shooting
	PrepareRing();

	Turn(ringflash,ON);
	delay(cfg.delayBeforeShooting);		// wait then turn on the camera

	Turn(camera,ON);
	delay(cfg.shootDuration);		// wait before doing the first drop

	Turn(camera,OFF);
	delay(cfg.delayAfterShooting);		// wait then turn on the camera

	Turn(ringflash,OFF);
	delay(UI_DELAY);

	updateScreen = true;	
}

