typedef struct {

	TriggerMode triggerMode = dropSequence;
	bool useTwoDrops = false;
	uint16_t delayBeforeShooting = 1000;
	uint16_t delayBeforeDrops = 100;
	uint16_t delayBetweenDropSequence = 100;
	uint16_t delayBetweenDropStream = 1000;
	uint16_t delayBeforeFlash = 300;
	uint16_t shootDuration = 2000;
	uint16_t delayAfterLaser = 50;
	uint16_t delayAfterSound = 0;
	uint16_t delayAfterShooting = 100;
	uint8_t lastWifiNum = 0;
	uint8_t ringSections = 5;
	uint8_t ringLEDs = 0;	// 0 = all
	uint8_t ringTotalLEDs = 60;	// 0 = all
	uint8_t ringBrightness = 3;
	uint8_t pixelHue = 0;
	uint8_t pixelSaturation = 255;
	uint8_t pixelValue = 40;
	bool enableExternalButton = false;
	bool enableJoyCentreButton = true;
	uint8_t joySetButtonRole = 2;		// 1 = fire
	uint8_t joyResetButtonRole = 1;	// 2 = save
	bool showRingWhileSetting = false;
	NeedleSize needleSize = twentyone;
	DropSize dropOneSize = DropSize::medium;
	DropSize dropTwoSize = DropSize::medium;
	
} CONFIGURATION;

//updateNumLEDs();
