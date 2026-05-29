#define BLYNK_TEMPLATE_ID "BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "BLYNK_TEMPLATE_NAME"


#include <DHT11.h>


char ssid[] = "wifi";
char pass[] = "passpass";
char auth[] = "************************";




#define dhtPin 3


DHT11 dht11(dhtPin);

const unsigned long MEASURE_TIMEOUT = 25000UL;  // 25ms = ~8m à 340m/s

/* Vitesse du son dans l'air en mm/us */
const float SOUND_SPEED = 340.0 / 1000;
int runPompeTest = 0;
int runMoteurTest = 0;

void setup() {
 
  pinMode(sol_Hum, INPUT);
  pinMode(echo, INPUT);
  pinMode(trig, OUTPUT);
  pinMode(pinPompe, OUTPUT);
  pinMode(pinRunMotor, OUTPUT);
  pinMode(pinBuz, OUTPUT);
  pinMode(pinLedDanger, OUTPUT);
  pinMode(pinLedSecces, OUTPUT);



  Serial.begin(9600);

  Serial.println("Connecting to wifi...");
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) { delay(500); }

  Serial.println("\nConnected to WiFi");
  digitalWrite(pinLedSecces, 1);
  Blynk.begin(auth, ssid, pass);

  pinMode(trig, OUTPUT);
  digitalWrite(trig, LOW);
  pinMode(echo, INPUT);
     Serial.begin(9600);
}


float destance() {
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long measure = pulseIn(echo, HIGH, MEASURE_TIMEOUT);
  float distance_mm = measure / 2.0 * SOUND_SPEED;
  Serial.print(distance_mm / 10.0, 2);
  Serial.print(F("cm, "));
  return distance_mm / 10.0;
}

void danger(int d) {

  if (d < 5) {
    digitalWrite(pinLedDanger, HIGH);
    tone (pinBuz, 600);
  } else {
    digitalWrite(pinLedDanger, LOW);
    noTone(pinBuz);
  }
}

void runPombe(int v) {
  digitalWrite(pinPompe, v);
  if(v==1){
  tone (pinBuz, 1000);
  delay(500);
  noTone(pinBuz);
  }
}

void runMoteur(int v) {
  digitalWrite(pinRunMotor, v);
}

BLYNK_WRITE(V3) {

  int value = param.asInt();
  Serial.printf("+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");
  runPompeTest = value;

  runPombe(value);
}

BLYNK_WRITE(V4) {

  int value = param.asInt();
  Serial.printf("---------------------------------------------------\n");
  runMoteurTest = value;
  runMoteur(value);
}
void loop() {
  Blynk.run();



  int moisturePercentage = map(analogRead(sol_Hum), 0, 1023, 0, 100);
  Serial.printf("Humidité du sol (%): %i \n", moisturePercentage);
  Blynk.virtualWrite(V0, moisturePercentage);
  if (runPompeTest == 0) {
    if (moisturePercentage < 20) runPombe(1);
    else runPombe(0);
  }



  int temp= 3;
  int hum = 0;
  int result = dht11.readTemperatureHumidity(temp, hum);

  Serial.print(temp);
  
  
  delay(200);
}
