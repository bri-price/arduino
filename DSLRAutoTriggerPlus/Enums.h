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

enum DropSize {
	small,
	medium,
	large
};
