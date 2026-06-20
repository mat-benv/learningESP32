#include <DHT.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

#define DHT_SENSOR_PIN  23 // ESP32 pin GPIO23 connected to DHT11 sensor
#define DHT_SENSOR_TYPE DHT11

DHT dht_sensor(DHT_SENSOR_PIN, DHT_SENSOR_TYPE);

const char* ssid = "";
const char* password = "";
WiFiClientSecure client;

String botToken = "";
String chatID = "";
UniversalTelegramBot bot(botToken, client);

const unsigned long BOT_MTBS = 1000; // mean time between scan messages
unsigned long bot_lasttime; // last time messages' scan has been done


void bot_setup()
{
  const String commands = F("["
                            "{\"command\":\"help\",  \"description\":\"Get bot usage help\"},"
                            "{\"command\":\"start\", \"description\":\"Message sent when you open a chat with a bot\"},"
                            "{\"command\":\"status\",\"description\":\"Answer device current status\"}" // no comma on last command
                            "]");
  bot.setMyCommands(commands);

}

String getTempHum(float tempC, float humi){

  String msg;

  // check whether the reading is successful or not
  if ( isnan(tempC) || isnan(humi)) {
    msg = "Failed to read from DHT sensor!";
  } else {
    msg = "Humidity: ";
    msg += humi;
    msg += "%";

    msg += "  |  ";

    msg += "Temperature: ";
    msg += tempC;
    msg += "°C";
  }
  return msg;
}

void handleNewMessages(int numNewMessages)
{
  
}


void setup() {
  Serial.begin(9600);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  client.setInsecure();
  bot.sendMessage(chatID, "Online");

  dht_sensor.begin(); // initialize the DHT sensor

  bot_setup();
}

void loop() {

  float humi  = dht_sensor.readHumidity();
  // read temperature in Celsius
  float tempC = dht_sensor.readTemperature();

  if (millis() - bot_lasttime > BOT_MTBS)
  {
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);

    while (numNewMessages)
    {
      Serial.println("got response");
      Serial.print("handleNewMessages ");
      Serial.println(numNewMessages);
      
      String answer;
      for (int i = 0; i < numNewMessages; i++)
      {
        telegramMessage &msg = bot.messages[i];
        Serial.println("Received " + msg.text);
        if (msg.text == "/help")
          answer = "So you need _help_, uh? me too! use /start or /status";
        else if (msg.text == "/start")
          answer = "Welcome my new friend! You are the first *" + msg.from_name + "* I've ever met";
        else if (msg.text == "/status")
          answer = getTempHum(tempC, humi);
        else
          answer = "Say what?";

        bot.sendMessage(msg.chat_id, answer, "Markdown");
      }
      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }

    bot_lasttime = millis();
  }

}
