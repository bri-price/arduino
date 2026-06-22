Adafruit_NeoPixel pixels(60, NEODATA_PIN, NEO_GRB + NEO_KHZ800);
Preferences preferences;

// OLED uses standard pins for SCL and SDA
// U8X8_SSD1306_128X64_NONAME_SW_I2C u8x8(SCL, SDA, U8X8_PIN_NONE);	 // OLEDs without Reset of the Display
U8X8_SSD1306_128X64_NONAME_HW_I2C u8x8(U8X8_PIN_NONE);

// Run a web server on port 80
AsyncWebServer server(80);

CONFIGURATION cfg;

// run time values
bool lastJoyLeft = false;
bool lastJoyRight = false;
bool lastJoyCentre = false;
bool lastButtonPressed = false;

MenuMode menuItem = MenuReady;

bool updateScreen = true;
int delayVal = 0;
int	downwardsDelay = 500;
int	sidewaysDelay = 501;
int	dropSequenceCount = 0;
double accelerationFactor = 1.3;
bool cameraTestIsRunning = false;
bool buttonTestIsRunning = false;
bool dropTestIsRunning = false;
bool dropStreamIsRunning = false;
unsigned long lastDropTime = 0;
bool solenoidTestIsRunning = false;
bool ringColTestIsRunning = false;
bool ringTestIsRunning = false;
bool ringSectionTestIsRunning = false;
bool ringOnOff = false;

bool waitingToShoot = false;
bool waitingToTestCamera = false;
bool waitingToTestFlash = false;
bool waitingToTestSolenoid = false;
bool waitingToTestDrop = false;
bool waitingToTestRingFlash = false;
bool waitingToCancel = false;

bool screenInPowerSave = false;

bool connectedToWifi = false;
int soundCalibrationLevel = 0;
int lightCalibrationLevel = 0;
int touchThreshold = 20;
int testSection = 0;
int testLoop = 5;
int maxLEDs = 0;

float batteryVoltage = 0;
int batteryReading = 0;
int batteryPercent = 0;

uint32_t pixelColour = 0;
bool whiteOnly = true;
uint32_t holdStartTime = 0;
uint32_t nextRepeatTime = 0;
uint32_t sleepTime = 0;

