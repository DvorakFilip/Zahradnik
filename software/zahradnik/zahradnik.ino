

#define SENSOR_AUOT 3
#define SENSOR_VCC 2


void setup() {

	Serial.begin(115200);
	delay(500);
	pinMode(SENSOR_VCC, OUTPUT);
	digitalWrite(SENSOR_VCC, HIGH);
	delay(500);

}



void loop() {
	int adcValue = analogRead(SENSOR_AUOT);
	int milivoltsValue = analogReadMilliVolts(SENSOR_AUOT);
	Serial.printf("ADC raw value: %d, milli volts value: %d\n", adcValue, milivoltsValue);
	delay(1000);
}
