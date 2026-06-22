
void InitMenu() {

	menuTitles[MenuTriggerMode] =							"      Mode      ";
	menuTitles[MenuRingSections] =						"Num sections    ";
	menuTitles[MenuRingTotalLEDs] =						"Num LEDS on ring";
	menuTitles[MenuRingLEDs] =								"Num LEDS to use ";
	menuTitles[MenuRingBrightness] =					"Ring Brightness ";
	menuTitles[MenuRingHue] =									"Ring Hue        ";
	menuTitles[MenuRingSaturation] =					"Ring Saturation ";
	menuTitles[MenuRingValue] =								"Ring Value      ";
	menuTitles[MenuTestRing] =								"Test Ring       ";
	menuTitles[MenuShowRing] =								"On While Testing";
	menuTitles[MenuRingOnOff] =								"Switch Ring     ";
	menuTitles[MenuDelayBeforeShooting] =			"Pre-shoot delay ";
	menuTitles[MenuDelayBeforeDrops] =				"Pre-drop delay  ";
	menuTitles[MenuNeedleSize] = 							"Needle size     ";
	menuTitles[MenuDropOneSize] = 						"1st drop size   ";
	menuTitles[MenuUseTwoDrops] = 						"Use 2 drops     ";
	menuTitles[MenuDropTwoSize] = 						"2nd drop size   ";
	menuTitles[MenuDelayBetweenDropSequence] = 	"Sequence delay  ";
	menuTitles[MenuDelayBetweenDropStream] = 		"Stream delay  ";
	menuTitles[MenuDelayBeforeFlash] = 					"Pre-flash delay ";
	menuTitles[MenuDelayAfterLaser] = 					"Post-laser delay";
	menuTitles[MenuDelayAfterSound] = 			"Post-sound delay";
	menuTitles[MenuShootDuration] = 				"Exposure time   ";
	menuTitles[MenuDelayAfterShooting] = 		"Post-shoot delay";
	menuTitles[MenuAlignLaser] = 						"Align laser     ";
	menuTitles[MenuCalibrateSoundLevel] =		"Calibrate sound ";
	menuTitles[MenuCalibrateLightLevel] =		"Calibrate light ";
	menuTitles[MenuTestCamera] =						"Test Camera     ";
	menuTitles[MenuTestButton] =						"Test Button     ";
	menuTitles[MenuTestFlash] =							"Test Flash      ";
	menuTitles[MenuTestSolenoid] =					"Test Solenoid   ";
	menuTitles[MenuTestDropSize] =					"Test Drop Size  ";
	menuTitles[MenuTestMicrophone] =				"Debug microphone";
	menuTitles[MenuSaveSettings] =					"      Save      ";
	menuTitles[MenuIPAddress] =							"   IP Address   ";
}

void DrawMenuItem() {

	char batteryString[17];  // 16 characters + null terminator

	switch (menuItem) {
		case MenuReady:
			PrintStringToOLED(1, F("AUTO CAM 1.2"), FontSize::small);
			PrintStringToOLED(2, F("READY"));
			PrintStringToOLED(3, F(""));

			ReadBatteryLevel();

			snprintf(
					batteryString,
					sizeof(batteryString),
					"%5.3fV  %3d%%",
					batteryVoltage,
					batteryPercent
			);
			PrintStringToOLED(7, "", FontSize::small);
			PrintStringToOLED(8, batteryString, FontSize::small);
			break;
				
		case MenuIPAddress:
			PrintStringToOLED(3, connectedToWifi ? WiFi.localIP().toString() : "disconnected");
			break;
		case MenuTriggerMode:
			PrintStringToOLED(3, triggerModes[cfg.triggerMode]);
			break;
		case MenuNeedleSize:
			PrintStringToOLED(3, needleSizes[cfg.needleSize]);
			break;
		case MenuUseTwoDrops:
			PrintYesNoToOLED(3, cfg.useTwoDrops);
			break;
		case MenuRingHue:
			PrintIntToOLED(3, cfg.pixelHue);
			break;
		case MenuRingSaturation:
			PrintIntToOLED(3, cfg.pixelSaturation);
			break;
		case MenuRingValue:
			PrintIntToOLED(3, cfg.pixelValue);
			break;
		case MenuShowRing:
			PrintYesNoToOLED(3, cfg.showRingWhileSetting);
			break;
		case MenuRingOnOff:
			PrintYesNoToOLED(3, ringOnOff);
			break;
		case MenuRingBrightness:
			PrintStringIntToOLED(3, "Level ", cfg.ringBrightness);
			break;
		case MenuRingSections:
			PrintIntToOLED(3, ringSectionVals[cfg.ringSections]);
			break;
		case MenuRingLEDs:
			if (cfg.ringLEDs == 0) {
				PrintStringIntToOLED(3, "All: ", cfg.ringLEDs);
			} else {
				PrintIntToOLED(3, cfg.ringLEDs);
			}
			break;
		case MenuDelayBeforeShooting:
			PrintIntStringToOLED(3, cfg.delayBeforeShooting, " ms");
			break;
		case MenuShootDuration:
			PrintIntStringToOLED(3, cfg.shootDuration, " ms");
			break;
		case MenuDelayBeforeDrops:
			PrintIntStringToOLED(3, cfg.delayBeforeDrops, " ms");
			break;
		case MenuDropOneSize:
			PrintStringToOLED(3, dropSizes[(int)cfg.dropOneSize]);
			break;
		case MenuDropTwoSize:
			PrintStringToOLED(3, dropSizes[(int)cfg.dropTwoSize]);
			break;
		case MenuDelayBetweenDropSequence:
			PrintIntStringToOLED(3, cfg.delayBetweenDropSequence, " ms");
			break;
		case MenuDelayBetweenDropStream:
			PrintIntStringToOLED(3, cfg.delayBetweenDropStream, " ms");
			break;
		case MenuDelayBeforeFlash:
			PrintIntStringToOLED(3, cfg.delayBeforeFlash, " ms");
			break;
		case MenuDelayAfterLaser:
			PrintIntStringToOLED(3, cfg.delayAfterLaser, " ms");
			break;
		case MenuDelayAfterSound:
			PrintIntStringToOLED(3, cfg.delayAfterSound, " ms");
			break;
		case MenuDelayAfterShooting:
			PrintIntStringToOLED(3, cfg.delayAfterShooting, " ms");
			break;
		case MenuAlignLaser:
			PrintStringToOLED(3, " ");
			break;
		case MenuCalibrateLightLevel:
			PrintStringToOLED(3, " ");
			break;
		case MenuCalibrateSoundLevel:
			PrintStringToOLED(3, " ");
			break;
		case MenuTestMicrophone:
			PrintStringToOLED(3, " ");
			break;
		case MenuSaveSettings:
			PrintStringToOLED(3, " ");
			break;
		case MenuTestCamera:
			PrintOnOffToOLED(3, cameraTestIsRunning);
			break;
		case MenuTestFlash:
			PrintStringToOLED(3, " ");
			break;
		case MenuTestRing:
			PrintOnOffToOLED(3, ringTestIsRunning || ringSectionTestIsRunning);
			break;
		case MenuTestButton:
			PrintOnOffToOLED(3, buttonTestIsRunning);
			break;
		case MenuTestSolenoid:
			PrintOnOffToOLED(3, solenoidTestIsRunning);
			break;
		case MenuTestDropSize:
			PrintOnOffToOLED(3, dropTestIsRunning);
			break;
		default:
			PrintIntToOLED(3, (int)menuItem);
			break;
	}
}

bool MenuItemIsValid() {

	// determines whether the newly selected menu item
	// should be shown, based on other configured options
	if (cfg.useTwoDrops == false && (menuItem == MenuDropTwoSize || menuItem == MenuDelayBetweenDropSequence)) {
		return false;
	}

	// first let's handle the common ones
	switch (menuItem) {
		case MenuReady:
		case MenuTriggerMode:
		case MenuDelayBeforeFlash:
		case MenuTestSolenoid:
		case MenuTestDropSize:
		case MenuTestCamera:
		case MenuTestButton:
		case MenuTestFlash:
		case MenuSaveSettings:
		case MenuIPAddress:
		case MenuShootDuration:
		case MenuDelayBeforeShooting:
			return true;
	}

	switch (cfg.triggerMode) {
		case laserTriggersFlash:
		case laserShootsCamera:
			return (
				menuItem == MenuAlignLaser ||
				menuItem == MenuDelayAfterLaser
			);
		case soundTriggersFlash:
		case soundShootsCamera:
			return (
				menuItem == MenuCalibrateSoundLevel ||
				menuItem == MenuTestMicrophone ||
				menuItem == MenuDelayAfterSound
			);
		case lightShootsCamera:
			return (
				menuItem == MenuCalibrateLightLevel || 
				menuItem == MenuDelayAfterSound
			);
		case ringFlashWhite:
			return (
				menuItem == MenuRingTotalLEDs ||
				menuItem == MenuRingBrightness ||
				menuItem == MenuShowRing ||
				menuItem == MenuRingOnOff
			);
		case ringSectionWhite:
			return (
				menuItem == MenuRingTotalLEDs ||
				menuItem == MenuRingLEDs ||
				menuItem == MenuRingBrightness ||
				menuItem == MenuShowRing ||
				menuItem == MenuRingOnOff ||
				menuItem == MenuRingSections ||
				menuItem == MenuRingLEDs
			);
		case ringFlashHSV:
			return (
				menuItem == MenuRingTotalLEDs ||
				menuItem == MenuRingHue ||
				menuItem == MenuRingSaturation ||
				menuItem == MenuRingValue ||
				menuItem == MenuShowRing ||
				menuItem == MenuRingOnOff
			);
		case ringSectionHSV:
			return (
				menuItem == MenuRingTotalLEDs ||
				menuItem == MenuRingLEDs ||
				menuItem == MenuRingHue ||
				menuItem == MenuRingSaturation ||
				menuItem == MenuRingValue ||
				menuItem == MenuShowRing ||
				menuItem == MenuRingSections ||
				menuItem == MenuRingLEDs
			);
		case manual:
			return (
				menuItem == MenuDelayBeforeDrops || 
				menuItem == MenuDropOneSize ||
				menuItem == MenuRingBrightness ||
				menuItem == MenuShowRing ||
				menuItem == MenuUseTwoDrops ||
				menuItem == MenuDelayBetweenDropStream ||
				menuItem == MenuDropTwoSize ||
				menuItem == MenuAlignLaser ||
				menuItem == MenuDelayAfterLaser ||
				menuItem == MenuCalibrateSoundLevel ||
				menuItem == MenuCalibrateLightLevel ||
				menuItem == MenuTestMicrophone ||
				menuItem == MenuDelayAfterSound ||
				menuItem == MenuTestButton ||
				menuItem == MenuTestSolenoid ||
				menuItem == MenuTestFlash ||
				menuItem == MenuDelayBetweenDropSequence ||
				menuItem == MenuDelayBeforeFlash
			);
		case dropStream:
			return (
				menuItem == MenuDelayBeforeDrops ||
				menuItem == MenuDelayBetweenDropStream
			);
		case dropSequence:
			return (
				menuItem == MenuDelayBeforeDrops ||
				menuItem == MenuDropOneSize ||
				menuItem == MenuUseTwoDrops ||
				menuItem == MenuDelayBetweenDropSequence ||
				menuItem == MenuDropTwoSize
			);
		default:
			return true;
	}
	return true;
}

void NextMenuItem(int menuDirection) {

	// move to the next menu item either up or down. Skip any that should
	// not be active, and loop round if it goes past the first or last
	int currentMenuItem = (int)menuItem  + menuDirection;

	// loop around
	if (currentMenuItem == -1) {
		currentMenuItem = ((int)MenuLastItem - 1);	
	} else if (currentMenuItem == (int)MenuLastItem) {
		currentMenuItem = 0;
	}	

	menuItem = (MenuMode)currentMenuItem;

	// do this after looping, in case the first or last one should not be active
	if (MenuItemIsValid() == false) {
		NextMenuItem(menuDirection);
	}
}