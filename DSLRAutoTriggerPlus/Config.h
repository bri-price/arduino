

void InitConfigFromPreferences() {

	preferences.begin("dslrtrig", true);
	cfg.triggerMode          = (TriggerMode)preferences.getUChar("trigMode",    (uint8_t)cfg.triggerMode);
	cfg.needleSize          = (NeedleSize)preferences.getUChar("needleSize",    (uint8_t)cfg.needleSize);
	cfg.useTwoDrops          = preferences.getBool ("twoDrops",    cfg.useTwoDrops);
	cfg.delayBeforeShooting  = preferences.getUShort("dlyShoot",   cfg.delayBeforeShooting);
	cfg.delayBeforeDrops     = preferences.getUShort("dlyDrops",   cfg.delayBeforeDrops);
	cfg.dropOneSize          = (DropSize)preferences.getUChar("drop1Size",  (uint8_t)cfg.dropOneSize);
	cfg.dropTwoSize          = (DropSize)preferences.getUChar("drop2Size",  (uint8_t)cfg.dropTwoSize);
	cfg.delayBetweenDropSequence    = preferences.getUShort("dlyBtwnDrp", cfg.delayBetweenDropSequence);
	cfg.delayBetweenDropStream    = preferences.getUShort("dlyBtwStrm", cfg.delayBetweenDropStream);
	cfg.delayBeforeFlash     = preferences.getUShort("dlyFlash",   cfg.delayBeforeFlash);
	cfg.shootDuration        = preferences.getUShort("shootDur",   cfg.shootDuration);
	cfg.delayAfterLaser      = preferences.getUShort("dlyLaser",   cfg.delayAfterLaser);
	cfg.delayAfterSound      = preferences.getUShort("dlySound",   cfg.delayAfterSound);
	cfg.delayAfterShooting   = preferences.getUShort("dlyAfterSht",cfg.delayAfterShooting);
	cfg.lastWifiNum          = preferences.getUChar ("lastWifi",   cfg.lastWifiNum);
	cfg.ringSections         = preferences.getUChar ("ringSects",  cfg.ringSections);
	cfg.ringLEDs             = preferences.getUChar ("ringLEDs",   cfg.ringLEDs);
	cfg.ringBrightness       = preferences.getUChar ("ringBright", cfg.ringBrightness);
	cfg.pixelHue             = preferences.getUChar ("pixelHue",   cfg.pixelHue);
	cfg.pixelSaturation      = preferences.getUChar ("pixelSat",   cfg.pixelSaturation);
	cfg.pixelValue           = preferences.getUChar ("pixelVal",   cfg.pixelValue);
	cfg.enableExternalButton = preferences.getBool  ("extButton",  cfg.enableExternalButton);
	cfg.enableJoyCentreButton= preferences.getBool  ("joyBtn",     cfg.enableJoyCentreButton);
	cfg.joySetButtonRole     = preferences.getUChar ("joySetRole", cfg.joySetButtonRole);
	cfg.joyResetButtonRole   = preferences.getUChar ("joyRstRole", cfg.joyResetButtonRole);
	cfg.showRingWhileSetting = preferences.getBool  ("showRing",   cfg.showRingWhileSetting);
	preferences.end();

	UpdateNumLEDs();
}

void SaveConfigToPreferences() {

	preferences.begin("dslrtrig", false);
	preferences.putUChar ("trigMode",    (uint8_t)cfg.triggerMode);
	preferences.putUChar ("needleSize",    (uint8_t)cfg.needleSize);
	preferences.putBool  ("twoDrops",    cfg.useTwoDrops);
	preferences.putUShort("dlyShoot",    cfg.delayBeforeShooting);
	preferences.putUShort("dlyDrops",    cfg.delayBeforeDrops);
	preferences.putUShort("drop1Size",   (uint8_t)cfg.dropOneSize);
	preferences.putUShort("dlyBtwnDrp",  cfg.delayBetweenDropSequence);
	preferences.putUShort("dlyBtwStrm",  cfg.delayBetweenDropStream);
	preferences.putUShort("drop2Size",   (uint8_t)cfg.dropTwoSize);
	preferences.putUShort("dlyFlash",    cfg.delayBeforeFlash);
	preferences.putUShort("shootDur",    cfg.shootDuration);
	preferences.putUShort("dlyLaser",    cfg.delayAfterLaser);
	preferences.putUShort("dlySound",    cfg.delayAfterSound);
	preferences.putUShort("dlyAfterSht", cfg.delayAfterShooting);
	preferences.putUChar ("lastWifi",    cfg.lastWifiNum);
	preferences.putUChar ("ringSects",   cfg.ringSections);
	preferences.putUChar ("ringLEDs",    cfg.ringLEDs);
	preferences.putUChar ("ringBright",  cfg.ringBrightness);
	preferences.putUChar ("pixelHue",    cfg.pixelHue);
	preferences.putUChar ("pixelSat",    cfg.pixelSaturation);
	preferences.putUChar ("pixelVal",    cfg.pixelValue);
	preferences.putBool  ("extButton",   cfg.enableExternalButton);
	preferences.putBool  ("joyBtn",      cfg.enableJoyCentreButton);
	preferences.putUChar ("joySetRole",  cfg.joySetButtonRole);
	preferences.putUChar ("joyRstRole",  cfg.joyResetButtonRole);
	preferences.putBool  ("showRing",    cfg.showRingWhileSetting);
	preferences.end();
}

void UpdateCurrentConfigValue(int direction) {

	switch (menuItem) {
		case MenuReady:
		case MenuIPAddress:
			break;
		case MenuTriggerMode:
			cfg.triggerMode = (TriggerMode)NormaliseIntVal8((uint8_t)cfg.triggerMode, 1, 0, 9, true, direction);
			break;
		case MenuNeedleSize:
			cfg.needleSize = (NeedleSize)NormaliseIntVal8((uint8_t)cfg.needleSize, 1, 0, 4, true, direction);
			break;
		case MenuUseTwoDrops:
			cfg.useTwoDrops = !cfg.useTwoDrops;
			break;
		case MenuShootDuration:
			cfg.shootDuration = NormaliseIntVal16(cfg.shootDuration, 10, 10, 5000, false, direction);
			break;
		case MenuDelayBeforeShooting:
			cfg.delayBeforeShooting = NormaliseIntVal16(cfg.delayBeforeShooting, 10, 0, 5000, false, direction);
			break;
		case MenuRingHue:
			cfg.pixelHue = NormaliseIntVal8(cfg.pixelHue, 1, 0, 255, true, direction);
			if (cfg.showRingWhileSetting) {
				ringColTestIsRunning = true;
				whiteOnly = false;
				Turn(ringflash, ON);
			}
			break;
		case MenuRingSaturation:
			cfg.pixelSaturation = NormaliseIntVal8(cfg.pixelSaturation, 1, 0, 255, false, direction);
			if (cfg.showRingWhileSetting) {
				ringColTestIsRunning = true;
				whiteOnly = false;
				Turn(ringflash, ON);
			}
			break;
		case MenuRingValue:
			cfg.pixelValue = NormaliseIntVal8(cfg.pixelValue, 1, 0, 255, false, direction);
			if (cfg.showRingWhileSetting) {
				ringColTestIsRunning = true;
				whiteOnly = false;
				Turn(ringflash, ON);
			}
			break;
		case MenuShowRing:
			cfg.showRingWhileSetting = !cfg.showRingWhileSetting;
			break;
			
		case MenuRingOnOff:
			ringOnOff = !ringOnOff;
			break;
		case MenuRingBrightness:
			cfg.ringBrightness = NormaliseIntVal8(cfg.ringBrightness, 1, 1, NUMLEVELS, false, direction);
			break;
		case MenuRingSections:
			cfg.ringSections = NormaliseIntVal8(cfg.ringSections, 1, 0, NUMSECTIONS - 1, false, direction);
			UpdateNumLEDs();
			break;
		case MenuRingLEDs:
			cfg.ringLEDs = NormaliseIntVal8(cfg.ringLEDs, 1, 1, maxLEDs, false, direction);
			break;
		case MenuDelayBeforeDrops:
			cfg.delayBeforeDrops = NormaliseIntVal16(cfg.delayBeforeDrops, 10, 0, 5000, false, direction);
			break;
		case MenuDropOneSize:
			cfg.dropOneSize = (DropSize)NormaliseIntVal8((uint8_t)cfg.dropOneSize, 1, 0, 2, false, direction);
			break;
		case MenuDropTwoSize:
			cfg.dropTwoSize = (DropSize)NormaliseIntVal8((uint8_t)cfg.dropTwoSize, 1, 0, 2, false, direction);
			break;
		case MenuDelayBetweenDropSequence:
			cfg.delayBetweenDropSequence = NormaliseIntVal16(cfg.delayBetweenDropSequence, 1, 10, 2000, false, direction);
			break;
		case MenuDelayBetweenDropStream:
			cfg.delayBetweenDropStream = NormaliseIntVal16(cfg.delayBetweenDropStream, 10, 100, 20000, false, direction);
			break;
			
		case MenuDelayBeforeFlash:
			cfg.delayBeforeFlash = NormaliseIntVal16(cfg.delayBeforeFlash, 1, 10, 2000, false, direction);
			break;
		case MenuDelayAfterLaser:
			cfg.delayAfterLaser = NormaliseIntVal16(cfg.delayAfterLaser, 1, 0, 2000, false, direction);
			break;
		case MenuDelayAfterSound:
			cfg.delayAfterSound = NormaliseIntVal16(cfg.delayAfterSound, 1, 0, 2000, false, direction);
			break;
		case MenuDelayAfterShooting:
			cfg.delayAfterShooting = NormaliseIntVal16(cfg.delayAfterShooting, 1, 0, 5000, false, direction);
			break;
		case MenuAlignLaser:
			RunLaserAlignment();
			break;
		case MenuCalibrateLightLevel:
			RunLightLevelCalibration();
			break;
		case MenuCalibrateSoundLevel:
			RunMicrophoneCalibration();
			break;
		case MenuTestMicrophone:
			ShowMicrophoneOutput();
			break;
		case MenuSaveSettings:
			SaveConfigToPreferences();
			PrintStringToOLED(3, "saved");
			updateScreen = false;
			break;
		case MenuTestCamera:
			TestCamera();
			break;
		case MenuTestFlash:
			TestFlash();
			break;
		case MenuTestRing:
			TestRingFlash();
			break;
		case MenuTestSolenoid:
			TestSolenoid();
			break;
		case MenuTestDropSize:
			TestDropSize();
			break;
		default:
			debug("Unhandled menu item: ");
			debugln((int)menuItem);
			break;
	}		
}