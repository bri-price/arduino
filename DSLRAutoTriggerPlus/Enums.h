enum Device {
	camera,
	focus,
	flash,
	laser,
	solenoid,
	microphone,
	photocell,
	ringflash
};

enum TriggerMode {
	dropSequence,
	dropStream,
	laserTriggersFlash,
	laserShootsCamera,
	soundTriggersFlash,
	soundShootsCamera,
	lightShootsCamera,
	ringFlashWhite,
	ringFlashHSV,
	ringSectionWhite,
	ringSectionHSV,
	manual
};

enum NeedleSize {
	fourteen,
	fifteen,
	eighteen,
	twentyone,
	twentytwo
};

enum class DropSize {
	small,
	medium,
	large
};

enum class FontSize {
	small,
	medium,
	large
};

enum MenuMode {
	MenuReady,
	MenuTriggerMode,
	MenuDelayBeforeShooting,
	MenuDelayBeforeDrops,
	MenuNeedleSize,
	MenuDropOneSize,
	MenuUseTwoDrops,
	MenuDropTwoSize,
	MenuDelayBetweenDropSequence,
	MenuDelayBetweenDropStream,
	MenuDelayBeforeFlash,
	MenuDelayAfterLaser,
	MenuAlignLaser,
	MenuDelayAfterSound,
	MenuCalibrateSoundLevel,
	MenuCalibrateLightLevel,
	MenuShootDuration,
	MenuDelayAfterShooting,
	MenuRingSections,
	MenuRingTotalLEDs,
	MenuRingLEDs,
	MenuRingBrightness,
	MenuRingHue,
	MenuRingSaturation,
	MenuRingValue,
	MenuShowRing,
	MenuRingOnOff,
	MenuTestRing,
	MenuTestCamera,
	MenuTestButton,
	MenuTestFlash,
	MenuTestDropSize,
	MenuTestSolenoid,
	MenuTestMicrophone,
	MenuSaveSettings,
	MenuIPAddress,
	MenuLastItem
};

