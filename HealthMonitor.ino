

#define BLYNK_TEMPLATE_ID "TMPL3w9Lo6i7C" 
#define BLYNK_TEMPLATE_NAME "Health monitor" 
#define BLYNK_AUTH_TOKEN "Slef4Pc0TTk6v92w-7lt0_rOw_HlscyO" 

#include <ESP8266WiFi.h> 
#include <BlynkSimpleEsp8266.h> 
#include <DHT.h> 

char ssid[] = "XXXXXXXXXX"; 
char pass[] = "XXXXXXXXXX"; 

#define DHTPIN D5 
#define DHTTYPE DHT11 

DHT dht(DHTPIN, DHTTYPE); 

#define REPORTING_PERIOD_MS 6000 

uint32_t tsLastReport = 0; 

void setup() { 
Serial.begin(115200); 
Serial.println("Health Monitor Demo Mode"); 
Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass); 
dht.begin();
randomSeed(analogRead(A0)); 
} 

void loop() { 
Blynk.run(); 
if (millis() - tsLastReport > REPORTING_PERIOD_MS) { 
float temp = dht.readTemperature(); 
float hum  = dht.readHumidity(); 
int fakeHR   = random(65, 95);   // Heart Rate (BPM) 
int fakeSpO2 = random(95, 100);  // Oxygen Saturation (%) 
Serial.println("------ DATA ------"); 
Serial.print("Temperature: "); 
Serial.print(temp); 
Serial.println(" C"); 
Serial.print("Humidity: "); 
Serial.print(hum); 
Serial.println(" %"); 
Serial.print("Heart Rate: "); 
Serial.print(fakeHR); 
Serial.println(" bpm"); 
Serial.print("SpO2: "); 
Serial.print(fakeSpO2); 
Serial.println(" %"); 
Serial.println("------------------"); 
String spo2Str = String(fakeSpO2) + " %"; 
String hrStr   = String(fakeHR) + " bpm"; 
Blynk.virtualWrite(V0, temp); 
Blynk.virtualWrite(V1, hum); 
Blynk.virtualWrite(V2, spo2Str); 
Blynk.virtualWrite(V3, hrStr); 
tsLastReport = millis(); 
} 
} 
