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
#include "Defines.h"
#include "PinDefinitions.h"
#include "Enums.h"
#include "Constants.h"
#include "Variables.h"
#include "Prototypes.h"

#include "Menu.h"
#include "Config.h"
#include "Battery.h"

#include "HelperFunctions.h"
#include "OLEDFunctions.h"
#include "RingFunctions.h"
#include "TestFunctions.h"
#include "Sound.h"
#include "Light.h"
#include "Laser.h"
#include "Drops.h"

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
		
					SaveConfigToPreferences();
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

void InitWire() {
	Wire.begin(SDA, SCL);
  Wire.setClock(400000);   // Fast I2C (400kHz)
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

void setup() {

	InitSerial();
	debugln("InitPreferences");
	InitConfigFromPreferences();
	debugln("InitGPIO");
	InitGPIO();
	debugln("InitWire");
	InitWire();
	debugln("InitOLED");
	InitOLED();
	debugln("InitWifi");
	InitWifi();
	ResetSleepTime();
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
	ResetSleepTime();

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
			ResetSleepTime();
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
		ResetSleepTime();
	} else if (joystickUp || joystickDown) {

		updateScreen = true;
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
		ResetSleepTime();

	} else {

		sidewaysDelay = MAXSIDEWAYSDELAY;
		accelerationFactor = 1;
		// check if the joystick button has been pressed, to initiate the process
		if ((buttonPressed && !lastButtonPressed && menuItem != MenuTestButton) || waitingToShoot) {
			waitingToShoot = false;
			RunSequence();
		} else if (joystickCentre && !lastJoyCentre) {
			SaveConfigToPreferences();
			PrintStringToOLED(3, F("saved"));
			updateScreen = false;
		}

		if (cameraTestIsRunning == false) {
			Turn(camera,OFF);
		}

		if (dropStreamIsRunning) {
			if (millis() - lastDropTime >= cfg.delayBetweenDropStream) {
				lastDropTime = millis();
				ResetSleepTime();	// don't sleep if streaming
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







