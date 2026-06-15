const int ringSectionVals[] = { 2, 3, 4, 5, 6, 10, 12, 15, 20, 30, 60 };
const int NUMSECTIONS = 11;

const uint32_t pixelColours[] = { 
	pixels.Color(0, 0, 0), 
	pixels.Color(10, 10, 10), 
	pixels.Color(20, 20, 20), 
	pixels.Color(40, 40, 40), 
	pixels.Color(80, 80, 80),
	pixels.Color(150, 150, 150),
	pixels.Color(255, 255, 255)
};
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

void InitMenu() {

// 	menuTitles[MenuReady] = 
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
	// menuTitles[MenuEnableExternalButton] =	"External button ";
	// menuTitles[MenuEnableJoyCentreButton] =	"Joystick button ";
	// menuTitles[MenuJoySetButtonRole] =			"SET button role ";
	// menuTitles[MenuJoyResetButtonRole] =		"RST button role ";
	menuTitles[MenuTestCamera] =						"Test Camera     ";
	menuTitles[MenuTestButton] =						"Test Button     ";
	menuTitles[MenuTestFlash] =							"Test Flash      ";
	menuTitles[MenuTestSolenoid] =					"Test Solenoid   ";
	menuTitles[MenuTestDropSize] =					"Test Drop Size  ";
	menuTitles[MenuTestMicrophone] =				"Debug microphone";
	menuTitles[MenuSaveSettings] =					"      Save      ";
	menuTitles[MenuIPAddress] =							"   IP Address   ";
}
