struct BatteryPoint {
  float voltage;
  int percent;
};

const BatteryPoint table[] = {
  {4.19,100},
  {4.14,95},
  {4.11,90},
  {4.08,85},
  {4.02,80},
  {3.98,75},
  {3.95,70},
  {3.91,65},
  {3.87,60},
  {3.85,55},
  {3.84,50},
  {3.82,45},
  {3.80,40},
  {3.79,35},
  {3.77,30},
  {3.75,25},
  {3.73,20},
  {3.70,15},
  {3.65,10},
  {3.55,5},
  {3.40,0}
};

int GetBatteryPercent(float v) {
  if (v >= table[0].voltage) return 100;
  if (v <= table[10].voltage) return 0;

  for (int i = 0; i < 20; i++) {
    if (v <= table[i].voltage && v >= table[i + 1].voltage) {
      float frac = (v - table[i + 1].voltage) /
                   (table[i].voltage - table[i + 1].voltage);
      return table[i + 1].percent +
             frac * (table[i].percent - table[i + 1].percent);
    }
  }

  return 0;
}

void ReadBatteryLevel() {

	batteryReading = analogRead(BATTERY_PIN);
	float adcVoltage = (batteryReading / 4095.0) * 3.3;  // assuming 12-bit ADC and 3.3 V reference
	batteryVoltage = adcVoltage * MAX_BATTERY_READING;
	batteryPercent = GetBatteryPercent(batteryVoltage);
}