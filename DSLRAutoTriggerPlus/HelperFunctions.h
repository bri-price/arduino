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

bool IsButtonPressed() {
	int iButton = digitalRead(BUTTON_PIN);
	return (iButton == LOW);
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