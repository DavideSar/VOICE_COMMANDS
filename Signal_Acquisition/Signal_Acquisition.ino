/* Defines  ----------------------------------------------------------*/
#define SENSOR_SAMPLES 4096  //buffer size
#define AXIS 1        //microphone is 1 axis
#define DOWNSAMPLE 7  //microphone as a very high data rate, we downsample it

/* Prototypes ----------------------------------------------------------*/
void get_microphone_data();  //function to collect buffer of sound

/* Global variables ----------------------------------------------------------*/
static uint16_t neai_ptr = 0;                               //pointers to fill for sound buffer
static float neai_buffer[SENSOR_SAMPLES * AXIS] = { 0.0 };  //souhnd buffer
int const AMP_PIN = A0;                                     // Preamp output pin connected to A0
int const DBG_PIN = D7;
int const BTN_PIN = 3;
int state = LOW;
int myloop = 0;

/* Setup function ----------------------------------------------------------*/
void setup() {
	pinMode(DBG_PIN, OUTPUT);
	pinMode(LED_BUILTIN, OUTPUT);
	pinMode(BTN_PIN, INPUT);
	Serial.begin(115200);
	while(!Serial);
	delay(10);
}

/* Infinite loop ----------------------------------------------------------*/
void loop() {
  static bool lastBtnState = LOW;
  bool currentBtnState = digitalRead(BTN_PIN);

  // Parte solo sul fronte di salita (LOW → HIGH)
  if (currentBtnState == HIGH && lastBtnState == LOW) {
    delay(100); // debounce
		digitalWrite(LED_BUILTIN, HIGH);
		delay(100);
    get_microphone_data();
  }
  lastBtnState = currentBtnState;
}

/* Functions declaration ----------------------------------------------------------*/
void get_microphone_data() {
	static uint16_t temp = 0;  //stock values
	int sub = 0;               //increment to downsample
	//while the buffer is not full
	while (neai_ptr < SENSOR_SAMPLES) {
		//we only get a value every DOWNSAMPLE (32 in this case)
		if (sub > DOWNSAMPLE) {
			/* Fill neai buffer with new accel data */
			neai_buffer[neai_ptr] = (float) analogRead(AMP_PIN);
			/* Increment neai pointer */
			neai_ptr++;
			sub = 0;  //reset increment
			digitalWrite(DBG_PIN, state);		//per debug, capire la velocità di campinamento
			state = !state;
		} else {
			//we read the sample even if we don't use it
			//else it is instantaneous and we don't downsample
			temp = analogRead(AMP_PIN);
		}
		sub++;
	}
	digitalWrite(LED_BUILTIN, LOW);
	//print the buffer values to send them via serial
	for (uint16_t i = 0; i < SENSOR_SAMPLES; i++) {
		Serial.print(neai_buffer[i]);
		Serial.print(" ");
	}
	Serial.print("\n");
	neai_ptr = 0;  //reset the beginning position
}