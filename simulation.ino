// Wokwi simulation version
const int CURRENT_PIN = A0;   // left knob
const int TEMP_PIN    = A1;   // right knob
const int LED_OVER    = 2;
const int LED_HOT     = 3;
const int LED_IDLE    = 4;
const int BUZZER      = 8;

const float I_OFF  = 0.08;
const float I_LOAD = 0.40;
const float I_MAX  = 1.00;
const float T_MAX  = 50.0;

unsigned long idleStart = 0, overStart = 0;

float readAverage(int pin) {
  long sum = 0;
  for (int i = 0; i < 20; i++) sum += analogRead(pin);
  return sum / 20.0;
}

void setup() {
  Serial.begin(9600);
  pinMode(LED_OVER, OUTPUT);
  pinMode(LED_HOT, OUTPUT);
  pinMode(LED_IDLE, OUTPUT);
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  float amps = readAverage(CURRENT_PIN) * 2.0 / 1023;    // 0 to 2 A
  float temp = readAverage(TEMP_PIN) * 100.0 / 1023;     // 0 to 100 C
  unsigned long now = millis();

  if (amps <= I_MAX) overStart = 0;
  else if (overStart == 0) overStart = now;
  bool over = overStart && (now - overStart > 2000);

  if (amps < I_OFF || amps >= I_LOAD) idleStart = 0;
  else if (idleStart == 0) idleStart = now;
  bool idle = idleStart && (now - idleStart > 30000);

  bool hot = temp > T_MAX;

  digitalWrite(LED_OVER, over);
  digitalWrite(LED_HOT, hot);
  digitalWrite(LED_IDLE, idle);

  if (over || hot || (idle && (now / 500) % 2)) tone(BUZZER, 1000);
  else noTone(BUZZER);

  Serial.print("Current (A): ");
  Serial.print(amps);
  Serial.print("   Temp (C): ");
  Serial.println(temp);
  delay(200);
}