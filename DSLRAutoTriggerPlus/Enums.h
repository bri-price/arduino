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
