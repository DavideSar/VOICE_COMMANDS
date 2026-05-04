#include "NanoEdgeAI.h"

float input_signal[NEAI_INPUT_SIGNAL_LENGTH * NEAI_INPUT_AXIS_NUMBER]; // Buffer of input values
float probabilities[NEAI_NUMBER_OF_CLASSES]; // Buffer of class probabilities
int id_class = 0;

#define SENSOR_SAMPLES      4096
#define AXIS                1
#define DOWNSAMPLE          7
#define LEARNING_ITERATIONS 100

uint8_t   similarity    = 0;
uint8_t   fail_count    = 0;
uint8_t   restore_count = 0;
uint8_t   sensibility   = 5;
int const AMP_PIN       = A0;

// ── Stato ─────────────────────────────────────────────────
const int BTN_PIN        = 3;
bool      anomaly_active = false;
bool      showButton     = false;

void fill_buffer(float sample_buffer[]) {
  static uint16_t temp = 0;
  int sub = 0;
  static uint16_t neai_ptr = 0;
  while (neai_ptr < SENSOR_SAMPLES) {
    if (sub > DOWNSAMPLE) {
      sample_buffer[neai_ptr] = analogRead(AMP_PIN);
      neai_ptr++;
      sub = 0;
    } else {
      temp = analogRead(AMP_PIN);
    }
    sub++;
  }
  neai_ptr = 0;
}

void setup() {
  Serial.begin(115200);
  while(!Serial);

  pinMode(BTN_PIN, INPUT);

  enum neai_state error_code = neai_classification_init();
  if (error_code != NEAI_OK) {
    /* This happens if the knowledge does not correspond to the library or if the library works into a not supported board. */
    Serial.println(F("Wrong knoledge or wrong board!"));
  }

  Serial.println("Ready!");

}

void loop() {
  static bool lastBtnState = LOW;
  bool currentBtnState = digitalRead(BTN_PIN);

  // Parte solo sul fronte di salita (LOW → HIGH)
  if (currentBtnState == HIGH && lastBtnState == LOW) {
    delay(100); // debounce
		digitalWrite(LED_BUILTIN, HIGH);
		delay(100);

    // Rilevamento normale
    
    Serial.println("Getting buffer");
    fill_buffer(input_signal);
    neai_classification(input_signal, probabilities, &id_class);
    Serial.print("Similarity -> "); Serial.println(neai_get_class_name(id_class));
    
  }
  lastBtnState = currentBtnState;
}