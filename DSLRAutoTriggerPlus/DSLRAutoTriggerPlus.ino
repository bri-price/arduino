/*

This sketch is written to work on an ESP32 dev kit board, for which I have designed a circuit board
Use board: "ESP 32 Wrover Module"

	(Note: 0,2,4,15,32,33 are touch pins, 34,35,36,39 are input only)

The sketch is designed to allow users to shoot a camera and fire a flash, to capture images in a controlled manner. It can be run in one of three modes:

	1. Water dropper mode: a solenoid is opened to create one or two water drops, which are then photographed when they hit a liquid below.
		The sequence is as follows:
			Open camera shutter (should be in Bulb mode)
			Open solenoid, wait, close solenoid, to get a drop of water.
			(If configured, wait, then open and close the solenoid again for a second drop of water)
			Wait
			Fire the flash
			Wait
			Close the camera shutter

		Use of a second drop is set in the configuration. All wait times are set in the configuration.

	2. Laser mode (flash): a laser emitter and sensor are aligned, and when something then breaks the beam, a photograph is taken
		The sequence is as follows:
			Open camera shutter (should be in Bulb mode)
			Wait until the beam is broken
			Wait
			Fire the flash
			Wait
			Close the camera shutter

		Configuration screens allow the user to align the laser with the sensor. All wait times are set in the configuration.
		
	3. Laser mode (camera): a laser emitter and sensor are aligned, and when something then breaks the beam, a photograph is taken
		The sequence is as follows:
			Wait until the beam is broken
			Wait
			Shoot the camera
			Wait

		Configuration screens allow the user to align the laser with the sensor. All wait times are set in the configuration.
	
	4. Sound mode (flash): a photograph is taken when the sound level goes high enough
		The sequence is as follows:
			Open camera shutter (should be in Bulb mode)
			Wait until the sound level goes up
			Wait
			Fire the flash
			Wait
			Close the camera shutter

		Configuration screens allow the sound level to be calibrated to the background level. All wait times are set in the configuration.
		
	5. Sound mode (camera): a photograph is taken when the sound level goes high enough
		The sequence is as follows:
			Wait until the sound level goes up
			Wait
			Shoot the camera
			Wait

		Configuration screens allow the sound level to be calibrated to the background level. All wait times are set in the configuration.
	
	The sequences can be triggered by pressing the button on the joystick, a separate button, or touching a capacitive touch plate (depending on config)

All configuration and mode settings can be done either by using a joystick to set the configuration on an attached OLED screen, or by connecting to the controller via a wifi hotspot and sending the configuration values from a web page.

Configuration options are as follows:

		Trigger Mode: 			toggle between the 5 trigger modes

	Mode 1:
	
		Use Two Drops:			true or false - sets the controller to release one or two drops
		Delay Before Shooting:	delay (in ms) between triggering the sequence to opening the camera shutter
		Delay Before Drops:		delay (in ms) between opening the camera shutter and starting the first drop
		Drop One Size:			time (in ms) to open the solenoid for the first drop
		Delay Between Drops:	delay (in ms) between closing the solenoid after the first drop to opening it for the second
		Drop Two Size:			time (in ms) to open the solenoid for the second drop (if configured)
		Delay Before Flash:		delay (in ms) between closing the solenoid after the final drop, to firing the flash

	Modes 2 & 3:
		Delay After Laser:		delay (in ms) between detecting the laser beam is broken and firing the flash (depending on configuration)

	Modes 4 & 5:	
		Delay After Sound:		delay (in ms) between detecting the sound level increase and firing the flash (depending on configuration)

	All modes:
		Delay After Shooting:	delay (in ms) between firing the flash and closing the shutter
		Enable Touch:			enable the capacitive touch sensor to initiate the sequence
		Enable Button:			enable the standalone button to initiate the sequence
		Enable Joy Button:		enable the joystick button to initiate the sequence

	The configuration screens also have the following options:

		Test Camera:			opens/closes the camera shutter, to test the physical cable connection is working
		Test Flash:				fires the flash, to test the physical cable connection is working
		Test Solenoid:			opens/closes the solenoid, to test the physical cable connection is working

		Align Laser:			helps the user align the laser with the sensor
		Calibrate Mic:			reads the background sound level to calibrate the sensor

		Save Settings:			saves all settings to NVS (non-volatile storage)


	
*/
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <U8x8lib.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_NeoPixel.h>
#include <LittleFS.h>
#include <ArduinoOTA.h>
#include "Secrets.h"
#include "Enums.h"
#include "Menu.h"
#include "Config.h"
#include "PinDefinitions.h"
#include "Defines.h"
#include "Variables.h"
#include "Constants.h"
#include "Battery.h"
#include "Prototypes.h"

bool InitLittleFS() {
	PrintCharsToOLED(7, "File System Init", FontSize::small);
  if(!LittleFS.begin(true)){
    debugln("An Error has occurred while mounting LittleFS");
		PrintCharsToOLED(8, "File System FAIL", FontSize::small);
		delay(UI_LONG_DELAY);
    return false;
  }
	PrintCharsToOLED(8, "File System OK", FontSize::small);
	delay(UI_LONG_DELAY);
  return true;
}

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

bool InitWifiSSID(char *ssid, char *pass) {

	int attempts = 0;

	PrintStringToOLED(3, ssid, FontSize::small);
	WiFi.mode(WIFI_OFF);
	delay(UI_DELAY);
	WiFi.mode(WIFI_STA);

	// We start by connecting to a WiFi network
	WiFi.begin(ssid, pass);

	// wait for up to 10 seconds to get connected
	while (WiFi.status() != WL_CONNECTED && attempts < 8) {
		delay(WIFI_DELAY);
		PrintToOLEDPosition(attempts, 4, ".", FontSize::small);
		attempts = attempts + 1;
	}

	if (WiFi.status() != WL_CONNECTED) {
		PrintStringToOLED(4, F("failed"), FontSize::small);
		return false;
	}

	randomSeed(micros());

	PrintStringToOLED(4, F("OK"), FontSize::small);
	delay(UI_LONG_DELAY);
	PrintStringToOLED(4, WiFi.localIP().toString(), FontSize::small);
	delay(UI_LONG_DELAY);
	connectedToWifi = true;
	return true;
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

void HandleCors(AsyncWebServerResponse *response) {
	response->addHeader("Access-Control-Allow-Origin", "*");
}

void InitServer() {
	
	PrintStringToOLED(5, F("Init server"), FontSize::small);

	server.on("/", HTTP_GET, [] (AsyncWebServerRequest *request) {
		request->send(LittleFS, "/index.html", "text/html");
	});
	server.on("/brightpoint.css", HTTP_GET, [] (AsyncWebServerRequest *request) {
		request->send(LittleFS, "/brightpoint.css", "text/css");
	});
	server.on("/index.css", HTTP_GET, [] (AsyncWebServerRequest *request) {
		request->send(LittleFS, "/index.css", "text/css");
	});
	server.on("/autotrigger.js", HTTP_GET, [] (AsyncWebServerRequest *request) {
		request->send(LittleFS, "/autotrigger.js", "application/javascript");
	});
	server.on("/jquery-3.3.1.min.js", HTTP_GET, [] (AsyncWebServerRequest *request) {
		request->send(LittleFS, "/jquery-3.3.1.min.js", "application/javascript");
	});
	server.on("/blank.png", HTTP_GET, [] (AsyncWebServerRequest *request) {
		request->send(LittleFS, "/blank.png", "image/png");
	});
	server.on("/check.png", HTTP_GET, [] (AsyncWebServerRequest *request) {
		request->send(LittleFS, "/check.png", "image/png");
	});
	server.on("/index.html", HTTP_GET, [] (AsyncWebServerRequest *request) {
		request->send(LittleFS, "/index.html", "text/html");
	});

	server.on("/test/camera", HTTP_POST, [] (AsyncWebServerRequest *request) {
		AsyncWebServerResponse *response = request->beginResponse(200, "text/plain", "OK");
		response->addHeader("Access-Control-Allow-Origin", "*");
		request->send(response);
		waitingToTestCamera = true;
		PrintStringToOLED(4, "API: test camera");
	});

	server.on("/test/flash", HTTP_POST, [] (AsyncWebServerRequest *request) {
		AsyncWebServerResponse *response = request->beginResponse(200, "text/plain", "OK");
		response->addHeader("Access-Control-Allow-Origin", "*");
		request->send(response);
		waitingToTestFlash = true;
		PrintStringToOLED(4, "API: test flash ");
	});
	
	server.on("/test/solenoid", HTTP_POST, [] (AsyncWebServerRequest *request) {
		AsyncWebServerResponse *response = request->beginResponse(200, "text/plain", "OK");
		response->addHeader("Access-Control-Allow-Origin", "*");
		request->send(response);
		waitingToTestSolenoid = true;
		PrintStringToOLED(4, "API: test sol   ");
	});

	server.on("/test/drop", HTTP_POST, [] (AsyncWebServerRequest *request) {
		AsyncWebServerResponse *response = request->beginResponse(200, "text/plain", "OK");
		response->addHeader("Access-Control-Allow-Origin", "*");
		request->send(response);
		waitingToTestDrop = true;
	});

	server.on("/test/ringflash", HTTP_POST, [] (AsyncWebServerRequest *request) {
		AsyncWebServerResponse *response = request->beginResponse(200, "text/plain", "OK");
		response->addHeader("Access-Control-Allow-Origin", "*");
		request->send(response);
		waitingToTestRingFlash = true;
	});

  server.on("/shoot", HTTP_POST, [] (AsyncWebServerRequest *request) {
		AsyncWebServerResponse *response = request->beginResponse(200, "text/plain", "OK");
		response->addHeader("Access-Control-Allow-Origin", "*");
		request->send(response);
		debugln("got shoot");
		waitingToShoot = true;
	});

  server.on("/shoot", HTTP_GET, [] (AsyncWebServerRequest *request) {
		AsyncWebServerResponse *response = request->beginResponse(200, "text/plain", "OK");
		response->addHeader("Access-Control-Allow-Origin", "*");
		request->send(response);
		waitingToShoot = true;
	});

  server.on("/cancel", HTTP_POST, [] (AsyncWebServerRequest *request) {
		AsyncWebServerResponse *response = request->beginResponse(200, "text/plain", "OK");
		response->addHeader("Access-Control-Allow-Origin", "*");
		request->send(response);
		debugln("got cancel");
		waitingToCancel = true;
	});

	server.on("/settings", HTTP_GET, [](AsyncWebServerRequest *request) {
		JsonDocument data;
      	AsyncResponseStream *response = request->beginResponseStream("application/json");
		response->addHeader("Access-Control-Allow-Origin", "*");
      	
		data["triggerMode"] = (int)cfg.triggerMode;
		data["needleSize"] = (int)cfg.needleSize;
		data["useTwoDrops"] = cfg.useTwoDrops;
		data["delayBeforeShooting"] = cfg.delayBeforeShooting;
		data["delayBeforeDrops"] = cfg.delayBeforeDrops;
		data["dropOneSize"] = (int)cfg.dropOneSize;
		data["delayBetweenDropSequence"] = cfg.delayBetweenDropSequence;
		data["delayBetweenDropStream"] = cfg.delayBetweenDropStream;
		data["dropTwoSize"] = (int)cfg.dropTwoSize;
		data["delayBeforeFlash"] = cfg.delayBeforeFlash;
		data["shootDuration"] = cfg.shootDuration;
		data["delayAfterLaser"] = cfg.delayAfterLaser;
		data["delayAfterSound"] = cfg.delayAfterSound;
		data["delayAfterShooting"] = cfg.delayAfterShooting;
		data["ringSections"] = cfg.ringSections;
		data["ringLEDs"] = cfg.ringLEDs;
		data["ringBrightness"] = cfg.ringBrightness;
		data["pixelHue"] = cfg.pixelHue;
		data["pixelSaturation"] = cfg.pixelSaturation;
		data["pixelValue"] = cfg.pixelValue;
		data["enableExternalButton"] = cfg.enableExternalButton;
		data["enableJoyCentreButton"] = cfg.enableJoyCentreButton;
		data["joySetButtonRole"] = cfg.joySetButtonRole;
		data["joyResetButtonRole"] = cfg.joyResetButtonRole;
		data["showRingWhileSetting"] = cfg.showRingWhileSetting;

		serializeJson(data, *response);
		request->send(response);
	});

	server.on("/settings", HTTP_POST, [] (AsyncWebServerRequest *request) {

		int params = request->params();
		for (int i = 0; i < params; i++) {
			const AsyncWebParameter *p = request->getParam(i);
			if (p->isPost()) {
				if (p->name() == "body") {

					JsonDocument doc;
					deserializeJson(doc, (char *)p->value().c_str());
		
					cfg.triggerMode          = (TriggerMode)(doc["triggerMode"] | (int)cfg.triggerMode);
					cfg.needleSize           = (NeedleSize)(doc["needleSize"]   | (int)cfg.needleSize);
					cfg.useTwoDrops          = doc["useTwoDrops"]          			| cfg.useTwoDrops;
					cfg.delayBeforeShooting  = doc["delayBeforeShooting"]  			| cfg.delayBeforeShooting;
					cfg.delayBeforeDrops     = doc["delayBeforeDrops"]     			| cfg.delayBeforeDrops;
					cfg.dropOneSize          = (DropSize)(doc["dropOneSize"]     | (int)cfg.dropOneSize);
					cfg.dropTwoSize          = (DropSize)(doc["dropTwoSize"]     | (int)cfg.dropTwoSize);
					cfg.delayBetweenDropSequence    = doc["delayBetweenDropSequence"]    			| cfg.delayBetweenDropSequence;
					cfg.delayBetweenDropStream    = doc["delayBetweenDropStream"]    			| cfg.delayBetweenDropStream;
					cfg.delayBeforeFlash     = doc["delayBeforeFlash"]     			| cfg.delayBeforeFlash;
					cfg.shootDuration        = doc["shootDuration"]        			| cfg.shootDuration;
					cfg.delayAfterLaser      = doc["delayAfterLaser"]      			| cfg.delayAfterLaser;
					cfg.delayAfterSound      = doc["delayAfterSound"]      			| cfg.delayAfterSound;
					cfg.delayAfterShooting   = doc["delayAfterShooting"]   			| cfg.delayAfterShooting;
					cfg.ringSections         = doc["ringSections"]         			| cfg.ringSections;
					cfg.ringLEDs             = doc["ringLEDs"]             			| cfg.ringLEDs;
					cfg.ringBrightness       = doc["ringBrightness"]       			| cfg.ringBrightness;
					cfg.pixelHue             = doc["pixelHue"]             			| cfg.pixelHue;
					cfg.pixelSaturation      = doc["pixelSaturation"]      			| cfg.pixelSaturation;
					cfg.pixelValue           = doc["pixelValue"]           			| cfg.pixelValue;
					cfg.enableExternalButton = doc["enableExternalButton"]  		| cfg.enableExternalButton;
					cfg.enableJoyCentreButton= doc["enableJoyCentreButton"] 		| cfg.enableJoyCentreButton;
					cfg.joySetButtonRole     = doc["joySetButtonRole"]     			| cfg.joySetButtonRole;
					cfg.joyResetButtonRole   = doc["joyResetButtonRole"]   			| cfg.joyResetButtonRole;
					cfg.showRingWhileSetting = doc["showRingWhileSetting"]  		| cfg.showRingWhileSetting;
		
					SaveSettings();
					updateScreen = true;
				}
				AsyncWebServerResponse *response = request->beginResponse(200, "text/plain", "Done");
				response->addHeader("Access-Control-Allow-Origin", "*");
				request->send(response);
				return;
			}
		}
		AsyncWebServerResponse *response = request->beginResponse(400, "text/plain", "No body");
		response->addHeader("Access-Control-Allow-Origin", "*");
		request->send(response);
	});

	PrintStringToOLED(6, F("Starting server "), FontSize::small);
	server.begin();
}

void InitConfig() {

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

void SaveSettings() {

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

void InitGPIO() {

	pinMode(SOLENOID_PIN, OUTPUT);
	Turn(solenoid,OFF);

	pinMode(FOCUS_PIN, OUTPUT);
	Turn(focus,OFF);

	pinMode(CAMERA_PIN, OUTPUT);
	Turn(camera,OFF);

	pinMode(FLASH_PIN, OUTPUT);
	Turn(flash,OFF);

	pinMode(JOY_UP_PIN, INPUT_PULLUP);
	digitalWrite(JOY_UP_PIN, HIGH);
	
	pinMode(JOY_DOWN_PIN, INPUT_PULLUP);
	digitalWrite(JOY_DOWN_PIN, HIGH);
		
	pinMode(JOY_LEFT_PIN, INPUT_PULLUP);
	digitalWrite(JOY_LEFT_PIN, HIGH);
		
	pinMode(JOY_RIGHT_PIN, INPUT_PULLUP);
	digitalWrite(JOY_RIGHT_PIN, HIGH);
		
	pinMode(JOY_MID_PIN, INPUT_PULLUP);
	digitalWrite(JOY_MID_PIN, HIGH);

	// commented out because the physical switches are no longer accessible		
	// pinMode(JOY_RST_PIN, INPUT_PULLUP);
	// digitalWrite(JOY_RST_PIN, HIGH);

	// pinMode(JOY_SET_PIN, INPUT_PULLUP);
	// digitalWrite(JOY_SET_PIN, HIGH);

	pinMode(BUTTON_PIN, INPUT_PULLUP);
	digitalWrite(BUTTON_PIN, HIGH);

	pinMode(LASER_DETECT_PIN, INPUT);
	pinMode(LASER_EMIT_PIN, OUTPUT);

	pinMode(BATTERY_PIN, INPUT);	
	analogReadResolution(12);

	pinMode(NEODATA_PIN, OUTPUT);
	pinMode(ANALOG_PIN, INPUT);
	
	Turn(laser,OFF);
}

void ReadBatteryLevel() {

	batteryReading = analogRead(BATTERY_PIN);
	float adcVoltage = (batteryReading / 4095.0) * 3.3;  // assuming 12-bit ADC and 3.3 V reference
	batteryVoltage = adcVoltage * MAX_BATTERY_READING;
	batteryPercent = GetBatteryPercent(batteryVoltage);
}

void InitSerial() {
	initserial
	debugln("");
	debugln("Initialised serial");
	delay(UI_DELAY);
}

void InitWifi() {
	
	int wifiNum = cfg.lastWifiNum;
	bool wifiConnected = false;
	int attempts = 0;

	PrintStringToOLED(2, F("Init Wifi"), FontSize::small);
	while (!wifiConnected) {

		wifiConnected = InitWifiSSID(ssid[wifiNum],password[wifiNum]);

		if (wifiConnected == false) {
			attempts++;
			wifiNum = wifiNum + 1;
			if (wifiNum == numSSIDs) {
				wifiNum = 0;
			}
		}
		if (attempts > 5) {
			debugln("WiFi failed after 6 attempts");
			break;
		}
	}
}

void setup() {

	InitSerial();
	debugln("InitConfig");
	InitConfig();
	debugln("InitGPIO");
	InitGPIO();
	debugln("InitWire");
	InitWire();
	debugln("InitOLED");
	InitOLED();
	debugln("InitWifi");
	InitWifi();
	debugln("InitServer");
	InitServer();
	debugln("InitLittleFS");
	InitLittleFS();
	debugln("InitMenu");
	InitMenu();
	delay(UI_LONG_DELAY);
	debugln("ResetOLED");
	ResetOLED();
	debugln("Done Setup");

	ArduinoOTA
  .onStart([]() {
		u8x8.clear();
		PrintStringToOLED(2, F("OTA Update"));
  })
  .onProgress([](unsigned int progress, unsigned int total) {

		char buf[16];
		int percent = (progress * 100) / total;
		PrintIntStringToOLED(3, percent, "%");
  })
  .onEnd([]() {
		PrintStringToOLED(3, "Complete");
  })
  .onError([](ota_error_t error) {
		PrintStringToOLED(3, "Failed");
  });
	ArduinoOTA.setHostname("DSLRTrigger");
  ArduinoOTA.begin();
}

bool IsButtonPressed() {
	int iButton = digitalRead(BUTTON_PIN);
	return (iButton == LOW);
}

void UpdateNumLEDs() {
	int numSections = ringSectionVals[cfg.ringSections];
	maxLEDs = cfg.ringTotalLEDs / numSections;

	if (cfg.ringLEDs > maxLEDs) {
		cfg.ringLEDs = maxLEDs;
	}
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
				SaveSettings();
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

void loop() {

	ArduinoOTA.handle();
	// first, handle updating the screen from the last rotary	use
	if (updateScreen) {
		updateScreen = false;

		if (menuItem != MenuReady) {
			String mn = String(menuItem);
			if ((int)menuItem < 10) {
				mn = "0" + mn;
			}

			String m = String("--- MENU  " + mn + " ---");
			PrintStringToOLED(1, m, FontSize::small);
			PrintStringToOLED(2, menuTitles[menuItem]);
		}

		DrawMenuItem();
	}

	// if we've used the joystick, there will be a delay that we want to
	// do AFTER we update the OLED, but only once. This value will get changed
	// every time we use the joystick, as sometimes it will speed up
	if (delayVal > 0) {
		delay(delayVal);
		delayVal = 0;
	}

	bool joystickUp = (digitalRead(JOY_UP_PIN) == LOW);
	bool joystickDown = (digitalRead(JOY_DOWN_PIN) == LOW);
	bool joystickLeft = (digitalRead(JOY_LEFT_PIN) == LOW);
	bool joystickRight = (digitalRead(JOY_RIGHT_PIN) == LOW);
	bool joystickCentre = (digitalRead(JOY_MID_PIN) == LOW);
	bool buttonPressed = (digitalRead(BUTTON_PIN) == LOW);

	if (menuItem == MenuTestButton && buttonPressed != lastButtonPressed) { 
			PrintOnOffToOLED(3, buttonPressed);
	}

	if (waitingToTestCamera) {
		waitingToTestCamera = false;
		TestCamera();
	}

	if (waitingToTestFlash) {
		waitingToTestFlash = false;
		TestFlash();
	}

	if (waitingToTestSolenoid) {
		waitingToTestSolenoid = false;
		TestSolenoid();
	}

	if (waitingToTestDrop) {
		waitingToTestDrop = false;
		TestDropSize();
	}

	if (waitingToTestRingFlash) {
		waitingToTestRingFlash = false;
		TestRingFlash();
	}

	if (ringSectionTestIsRunning) {
		TestRingSection();
	}

	if (screenInPowerSave) {
		if (joystickLeft || joystickRight || joystickUp || joystickDown || joystickCentre) {
			joystickLeft = false;
			joystickRight = false;
			joystickUp = false;
			joystickDown = false;
			joystickCentre = false;
			TurnOLEDPowerSaveOff();
			sleepTime = millis() + SLEEP_TIME;
		}
	}

	if (joystickLeft || joystickRight) {

		// if the joystick has moved sideways, we change the setting value
		// also, the screen will need to be updated
		updateScreen = true;					
		if (joystickLeft != lastJoyLeft || joystickRight != lastJoyRight) {
			// the joystick has changed, so use the initial values
			holdStartTime = millis();
			nextRepeatTime = millis() + INITIAL_DELAY;
			UpdateCurrentConfigValue(joystickRight ? 1 : -1);
		} else {
			if (millis() >= nextRepeatTime)
			{
				UpdateCurrentConfigValue(joystickRight ? 1 : -1);

				uint32_t heldFor = millis() - holdStartTime;
				if (heldFor >= ACCEL_TIME)
					nextRepeatTime = millis() + FAST_REPEAT;
				else
					nextRepeatTime = millis() + SLOW_REPEAT;
			}
		}
		sleepTime = millis() + SLEEP_TIME;
	} else if (joystickUp || joystickDown) {

		updateScreen = true;
		sleepTime = millis() + SLEEP_TIME;

		NextMenuItem(joystickUp ? -1 : 1);
		delayVal = downwardsDelay;

		cameraTestIsRunning = false;
		solenoidTestIsRunning = false;
		ringTestIsRunning = false;
		ringColTestIsRunning = false;
		ringSectionTestIsRunning = false;

		Turn(camera,OFF);
		Turn(focus,OFF);
		Turn(solenoid,OFF);
		Turn(laser,OFF);
		Turn(flash,OFF);
		Turn(ringflash, OFF);

	} else {

		sidewaysDelay = MAXSIDEWAYSDELAY;
		accelerationFactor = 1;
		// check if the joystick button has been pressed, to initiate the process
		if ((buttonPressed && !lastButtonPressed && menuItem != MenuTestButton) || waitingToShoot) {
			waitingToShoot = false;
			RunSequence();
		} else if (joystickCentre && !lastJoyCentre) {
			SaveSettings();
			PrintStringToOLED(3, F("saved"));
			updateScreen = false;
		}

		if (cameraTestIsRunning == false) {
			Turn(camera,OFF);
		}

		if (dropStreamIsRunning) {
			if (millis() - lastDropTime >= cfg.delayBetweenDropStream) {
				lastDropTime = millis();
				sleepTime = millis() + SLEEP_TIME;	// don't sleep if streaming
				DoADrop();
			}
		}

		Turn(focus,OFF);
		Turn(laser,OFF);
		Turn(flash,OFF);
		if (solenoidTestIsRunning == false) {
			Turn(solenoid,OFF);
		}
		if (ringTestIsRunning == false && 
			ringColTestIsRunning == false &&
			ringSectionTestIsRunning == false) {
			Turn(ringflash, OFF);
		}

		if (joystickLeft == false && joystickRight == false  && nextRepeatTime != 0) {
			holdStartTime = 0;
			nextRepeatTime = 0;
			debugln("reset repeat time");
		}

		if (millis() >= sleepTime && screenInPowerSave == false) {
			TurnOLEDPowerSaveOn();
		}

	}
	lastJoyLeft = joystickLeft;
	lastJoyRight = joystickRight;
	lastJoyCentre = joystickCentre;
	lastButtonPressed = buttonPressed;
}

void InitWire() {
	Wire.begin(SDA, SCL);
  Wire.setClock(400000);   // Fast I2C (400kHz)
}

void InitOLED() {

	u8x8.begin();
  u8x8.setPowerSave(0);	

	PrintStringToOLED(1, F("AUTO CAM 1.2"), FontSize::small);
	sleepTime = millis() + SLEEP_TIME;

}

void ResetOLED() {
	ClearScreen();
	PrintStringToOLED(1, F("AUTO CAM 1.2"), FontSize::small);
}

void ClearScreen() {
	u8x8.clearDisplay();
}

void TurnOLEDPowerSaveOff() {
	screenInPowerSave = false;
	u8x8.setPowerSave(0);
}

void TurnOLEDPowerSaveOn() {
	screenInPowerSave = true;
	u8x8.setPowerSave(1);
}


// this is just here to make the rest of the sequence code look more readable
void Turn(Device device, int onOff) {
	switch (device) {
		case camera:
			digitalWrite(CAMERA_PIN, onOff); 
			break;
		case focus:
			digitalWrite(FOCUS_PIN, onOff); 
			break;
		case flash:
			digitalWrite(FLASH_PIN, onOff); 
			break;
		case laser:
			digitalWrite(LASER_EMIT_PIN, onOff); 
			break;
		case solenoid:
			digitalWrite(SOLENOID_PIN, onOff); 
			break;
		case ringflash:
			if (onOff == OFF) {
				LightRingOff();
			} else {
				LightRingAll();
			}
			break;
		default:
			debug("Unhandled device: ");
			debugln((int)device);
			break;	
	}
}

void RunSequence() {
	if (cfg.triggerMode == dropSequence) {
		RunDropperSequence();
	} else if (cfg.triggerMode == dropStream) {
		ToggleDropperStream();
	} else if (cfg.triggerMode == laserTriggersFlash || cfg.triggerMode == laserShootsCamera) {
		RunLaserSequence();
	} else if (cfg.triggerMode == soundTriggersFlash || cfg.triggerMode == soundShootsCamera) {
		RunListenerSequence();
	} else if (cfg.triggerMode == lightShootsCamera) {
		RunWatcherSequence();
	} else if (cfg.triggerMode == ringFlashWhite) {
		whiteOnly = true;
		RunRingSequence();
	} else if (cfg.triggerMode == ringFlashHSV) {
		whiteOnly = false;
		RunRingSequence();
	} else if (cfg.triggerMode == ringSectionWhite) {
		whiteOnly = true;
		RunRingSectionsSequence();
	} else if (cfg.triggerMode == ringSectionHSV) {
		whiteOnly = false;
		RunRingSectionsSequence();
	} else {
		debug("Unhandled RunSequence");
	}
}

bool DelayWithCancel(int delayMS){

	int loops = delayMS / 100;

	for (int loop = 0; loop < loops; loop++) {
		delay(100);
		if (waitingToCancel) {
			waitingToCancel = false;
			return true;
		}
	}
	return false;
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

uint16_t NormaliseIntVal16(uint16_t v, uint16_t stepamount, uint16_t minimum, uint16_t maximum, bool loopValues, int direction) {

	if (direction > 0) {
		if ((maximum - v) < stepamount) { // the stepamount would take us over the max, so
			return loopValues ? minimum : maximum;
		}
	} else {
		if ((v - minimum) < stepamount) { // the stepamount would take us below the min, so
			return loopValues ? maximum : minimum;
		}
	}

	return v + (stepamount * direction);
}

uint8_t NormaliseIntVal8(uint8_t v, uint8_t stepamount, uint8_t minimum, uint8_t maximum, bool loopValues, int direction) {

	if (direction > 0) {
		if ((maximum - v) < stepamount) { // the stepamount would take us over the max, so
			return loopValues ? minimum : maximum;
		}
	} else {
		if ((v - minimum) < stepamount) { // the stepamount would take us below the min, so
			return loopValues ? maximum : minimum;
		}
	}
	return v + (stepamount * direction);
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

