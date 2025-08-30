#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>
#include <ArduinoJson.h>

const char* ssid = "Redmi Note 9S";
const char* password = "46552003";
const char* FIREBASE_HOST ="smarthome-f802f-default-rtdb.firebaseio.com";
const char* FIREBASE_AUTH="SlZufiwlp9TJsbB0eN1H7GCsolr1";
const char* databaseURL="https://smarthome-f802f-default-rtdb.firebaseio.com/data.json";

#define DHT_PIN  13
#define LED_AIR_COOLER 22
#define LED_AIR_CONDITIONER 21
#define LED_TV 32
#define LED_PS5 19
#define LED_SPEAKER 25
#define LED_OFFICE_LAMP 26
#define LED_DESK_LAMP 27
#define LED_PRINTER 14

#define LED_MAINLIGHT 12
#define POT_MAINLIGHT 35

#define BUTTON_AIR_COOLER 18
#define BUTTON_AIR_CONDITIONER 5
#define BUTTON_TV 17
#define BUTTON_PS5 16
#define BUTTON_SPEAKER 4
#define BUTTON_OFFICE_LAMP 0
#define BUTTON_DESK_LAMP 23
#define BUTTON_PRINTER 15


DHT dht(DHT_PIN, DHT11);

void setup(){
  Serial.begin(9600);
  WiFi.begin(ssid, password);
  while(WiFi.status() != WL_CONNECTED){
    Serial.println("Connecting to wifi.........");
  }
  Serial.println("Connected to wifi");
  dht.begin();
  pinMode(LED_AIR_COOLER, OUTPUT);
  pinMode(LED_AIR_CONDITIONER, OUTPUT);
    pinMode(LED_TV, OUTPUT);
  pinMode(LED_PS5, OUTPUT);
  pinMode(LED_SPEAKER, OUTPUT);
    pinMode(LED_OFFICE_LAMP, OUTPUT);
  pinMode(LED_DESK_LAMP, OUTPUT);
  pinMode(LED_PRINTER, OUTPUT);

    pinMode(LED_MAINLIGHT, OUTPUT);
  pinMode(POT_MAINLIGHT, INPUT);

  pinMode(BUTTON_AIR_COOLER, INPUT_PULLUP);
  pinMode(BUTTON_AIR_CONDITIONER, INPUT_PULLUP);
  pinMode(BUTTON_TV, INPUT_PULLUP);
  pinMode(BUTTON_PS5, INPUT_PULLUP);
  pinMode(BUTTON_SPEAKER, INPUT_PULLUP);
  pinMode(BUTTON_OFFICE_LAMP, INPUT_PULLUP);
  pinMode(BUTTON_DESK_LAMP, INPUT_PULLUP);
  pinMode(BUTTON_PRINTER, INPUT_PULLUP);
}

// Declare old values
int oldMainlightPotIntensity = -1;
int oldMainlightFirebaseIntensity = -1;

// Declare last update times
unsigned long lastMainlightPotUpdate = 0;
unsigned long lastMainlightFirebaseUpdate = 0;

bool oldButtonAirCoolerState = HIGH;
bool oldButtonAirConditionerState = HIGH;
bool oldButtonTVState = HIGH;
bool oldButtonPS5State = HIGH;
bool oldButtonSpeakerState = HIGH;
bool oldButtonOfficeLampState = HIGH;
bool oldButtonDeskLampState = HIGH;
bool oldButtonPrinterState = HIGH;

void loop(){

  int but = digitalRead(25);
  float doAm = dht.readHumidity();
  float nhietDo = dht.readTemperature();

  int mainlightPotValue = analogRead(POT_MAINLIGHT);

  int mainlightPotIntensity = map(mainlightPotValue, 0, 4095, 0, 100);


  Serial.printf("do am: %.2f%% , nhiet do: %.2fC\n", doAm, nhietDo);

  String data= String("{\"nhiet do\":") + String(nhietDo) + String(",\"do am\":") + String(doAm) + String("}");
  HTTPClient http;
  http.begin(databaseURL);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", FIREBASE_AUTH);
  int httpResponseCode = http.PUT(data);

  if(httpResponseCode > 0){
    Serial.print("Data sent successfully, response code: ");
    Serial.println(httpResponseCode);
  }
  else{
    Serial.print("Error sending data, response code: ");
    Serial.println(httpResponseCode);
  }
  http.end();

  bool buttonAirCoolerState = digitalRead(BUTTON_AIR_COOLER);
  if (buttonAirCoolerState == LOW && oldButtonAirCoolerState == HIGH) {
    bool newState = !digitalRead(LED_AIR_COOLER);
    digitalWrite(LED_AIR_COOLER, newState);
    updateDeviceState("air-cooler", newState);
  }
  oldButtonAirCoolerState = buttonAirCoolerState;

    bool buttonAirConditionerState = digitalRead(BUTTON_AIR_CONDITIONER);
    if (buttonAirConditionerState == LOW && oldButtonAirConditionerState == HIGH) {
    bool newState = !digitalRead(LED_AIR_CONDITIONER);
    digitalWrite(LED_AIR_CONDITIONER, newState);
    updateDeviceState("air-conditioner", newState);
    }
    oldButtonAirConditionerState = buttonAirConditionerState;

    bool buttonTVState = digitalRead(BUTTON_TV);
    if (buttonTVState == LOW && oldButtonTVState == HIGH) {
    bool newState = !digitalRead(LED_TV);
    digitalWrite(LED_TV, newState);
    updateDeviceState("tv", newState);
    }
    oldButtonTVState = buttonTVState;
    
    bool buttonPS5State = digitalRead(BUTTON_PS5);
    if (buttonPS5State == LOW && oldButtonPS5State == HIGH) {
    bool newState = !digitalRead(LED_PS5);
    digitalWrite(LED_PS5, newState);
    updateDeviceState("ps5", newState);
    }
    oldButtonPS5State = buttonPS5State;

    bool buttonSpeakerState = digitalRead(BUTTON_SPEAKER);
    if (buttonSpeakerState == LOW && oldButtonSpeakerState == HIGH) {
    bool newState = !digitalRead(LED_SPEAKER);
    digitalWrite(LED_SPEAKER, newState);
    updateDeviceState("speaker", newState);
    }
    oldButtonSpeakerState = buttonSpeakerState;

    bool buttonOfficeLampState = digitalRead(BUTTON_OFFICE_LAMP);
    if (buttonOfficeLampState == LOW && oldButtonOfficeLampState == HIGH) {
    bool newState = !digitalRead(LED_OFFICE_LAMP);
    digitalWrite(LED_OFFICE_LAMP, newState);
    updateDeviceState("office-lamp", newState);
    }
    oldButtonOfficeLampState = buttonOfficeLampState;

    bool buttonDeskLampState = digitalRead(BUTTON_DESK_LAMP);
    if (buttonDeskLampState == LOW && oldButtonDeskLampState == HIGH) {
      bool buttonDeskLampState = digitalRead(BUTTON_DESK_LAMP);
Serial.println(buttonDeskLampState);  // Add this line
    bool newState = !digitalRead(LED_DESK_LAMP);
    digitalWrite(LED_DESK_LAMP, newState);
    updateDeviceState("desk-lamp", newState);
    }
    oldButtonDeskLampState = buttonDeskLampState;

    bool buttonPrinterState = digitalRead(BUTTON_PRINTER);
    if (buttonPrinterState == LOW && oldButtonPrinterState == HIGH) {
    bool newState = !digitalRead(LED_PRINTER);
    digitalWrite(LED_PRINTER, newState);
    updateDeviceState("printer", newState);
    }
    oldButtonPrinterState = buttonPrinterState;

  // Get device status
http.begin(String("https://") + FIREBASE_HOST + "/devices.json");
http.addHeader("Authorization", FIREBASE_AUTH);
int httpCode = http.GET();
if(httpCode > 0){
  String payload = http.getString();
  Serial.println(payload);
  DynamicJsonDocument doc(1024);
  deserializeJson(doc, payload);
  digitalWrite(LED_AIR_COOLER, doc["air-cooler"]["active"].as<bool>() ? HIGH : LOW);
  digitalWrite(LED_AIR_CONDITIONER, doc["air-conditioner"]["active"].as<bool>() ? HIGH : LOW);
  digitalWrite(LED_DESK_LAMP, doc["desk-lamp"]["active"].as<bool>() ? HIGH : LOW);
  digitalWrite(LED_TV, doc["tv"]["active"].as<bool>() ? HIGH : LOW);
  digitalWrite(LED_OFFICE_LAMP, doc["office-lamp"]["active"].as<bool>() ? HIGH : LOW);
  digitalWrite(LED_PRINTER, doc["printer"]["active"].as<bool>() ? HIGH : LOW);
  digitalWrite(LED_PS5, doc["ps5"]["active"].as<bool>() ? HIGH : LOW);
  digitalWrite(LED_SPEAKER, doc["speaker"]["active"].as<bool>() ? HIGH : LOW);
}
http.end();

// If there is a change in potentiometer value, update the light intensity and the last update time
    if(mainlightPotIntensity != oldMainlightPotIntensity){
      analogWrite(LED_MAINLIGHT, mainlightPotIntensity);
      lastMainlightPotUpdate = millis();
    }

    // Get light intensity from Firebase
  http.begin(String("https://") + FIREBASE_HOST + "/Light.json");
  http.addHeader("Authorization", FIREBASE_AUTH);
  httpCode = http.GET();
  if(httpCode > 0){
    String payload = http.getString();
    Serial.println(payload);
    DynamicJsonDocument doc(1024);
    deserializeJson(doc, payload);
    int mainlightFirebaseIntensity = doc["Livingroom"]["Brightness"].as<int>();

    // If there is a change in Firebase value and it's more recent than the potentiometer value, update the light intensity and the last update time
    if(mainlightFirebaseIntensity != oldMainlightFirebaseIntensity && millis() > lastMainlightPotUpdate){
      analogWrite(LED_MAINLIGHT, mainlightFirebaseIntensity);
      lastMainlightFirebaseUpdate = millis();
      oldMainlightFirebaseIntensity = mainlightFirebaseIntensity;
    }
  }
  http.end();

  // If there is a change in potentiometer value and it's more recent than the Firebase value, update the light intensity and the last update time
  if(mainlightPotIntensity != oldMainlightPotIntensity && millis() > lastMainlightFirebaseUpdate){
    analogWrite(LED_MAINLIGHT, mainlightPotIntensity);
    lastMainlightPotUpdate = millis();
    oldMainlightPotIntensity = mainlightPotIntensity;

    data = String("{\"Livingroom\":{\"Brightness\":") + String(mainlightPotIntensity) + String("}}");
    http.begin(String("https://") + FIREBASE_HOST + "/Light.json");
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Authorization", FIREBASE_AUTH);
    httpResponseCode = http.PATCH(data);

if(httpResponseCode > 0){
      Serial.print("Data updated successfully, response code: ");
      Serial.println(httpResponseCode);
    }
    else{
      Serial.print("Error updating data, response code: ");
      Serial.println(httpResponseCode);
    }
    http.end();
  }
}

void updateDeviceState(String device, bool state) {
  HTTPClient http;
  String path = String("https://") + FIREBASE_HOST + "/devices/" + device + "/active.json";
  http.begin(path);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", FIREBASE_AUTH);
  int httpResponseCode = http.PUT(state ? "true" : "false");
  if(httpResponseCode > 0){
    Serial.print("Data updated successfully, response code: ");
    Serial.println(httpResponseCode);
  }
  else{
    Serial.print("Error updating data, response code: ");
    Serial.println(httpResponseCode);
  }
  http.end();
}