const int ringSectionVals[] = { 2, 3, 4, 5, 6, 10, 12, 15, 20, 30, 60 };
const int NUMSECTIONS = 11;

// const uint32_t pixelColours[] = { 
// 	pixels.Color(0, 0, 0), 
// 	pixels.Color(10, 10, 10), 
// 	pixels.Color(20, 20, 20), 
// 	pixels.Color(40, 40, 40), 
// 	pixels.Color(80, 80, 80),
// 	pixels.Color(150, 150, 150),
// 	pixels.Color(255, 255, 255)
// };
const int NUMLEVELS = 6;

String triggerModes[] = {
	"Drop Sequence",
	"Constant Stream",
	"Laser - Flash",
	"Laser - Camera",
	"Sound - Flash",
	"Sound - Camera",
	"Light - Camera",
	"Ring Flash Whi",
	"Ring Flash HSV",
	"Ring Section Whi",
	"Ring Section HSV",
	"Manual Camera"
};

String needleSizes[] = {
	"14G - Blue",
	"15G - Purple",
	"18G - Green",
	"21G - Orange",
	"22G - Brown"
};

String buttonRoles[] = {
	"None",
	"Init sequence",
	"Save settings"
};

String dropSizes[] = {
	"Small",
	"Medium",
	"Large"
};
						
const int dropDelays[] = {
	60,
	100,
	160
};

String menuTitles[MenuLastItem];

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

