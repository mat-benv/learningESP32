#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

const char* ssid = "";
const char* password = "";
WiFiClientSecure client;

String botToken = "";
String chatID = "";
UniversalTelegramBot bot(botToken, client);

#define WATER_SENSOR_PIN 33
#define BUZZER_PIN 21
int water_state;
int prev_water_state;

bool water_sensor(int analog){ //digital was not working, analog value was 1200 or less for water contact, 4095 for not
  return analog < 2000;
}

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  client.setInsecure();
  bot.sendMessage(chatID, "Online");
  water_state = analogRead(WATER_SENSOR_PIN);
}

void loop() {
  prev_water_state = water_state;
  water_state = analogRead(WATER_SENSOR_PIN);
  delay(5000);
  Serial.println(water_state);
  if(!water_sensor(prev_water_state) && water_sensor(water_state)){
    String msg = "Water leakage is detected!";
    Serial.println(msg);
    bot.sendMessage(chatID, msg);
    digitalWrite(BUZZER_PIN, HIGH);
  }
  else
  if (water_sensor(prev_water_state) && !water_sensor(water_state)) {
    Serial.println("No water.");
    digitalWrite(BUZZER_PIN, LOW);
  }
}