#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// ====== Konfigurasi WiFi ======
const char *ssid = "Subhanallah";
const char *password = "muhammadnabiyullah";

// ====== Konfigurasi Telegram ======
// Buat bot di @BotFather -> dapatkan token
String botToken = "7779292156:AAFd5BAh0fsX_6Rc5RygWmWucUr_I6C4TxE";
// Chat ID bisa didapat dari @userinfobot
String chatID = "8374595036";

// ====== Pin Sensor ======
#define MQ2_PIN 33
// #define PIR_PIN 35
#define BUZZ_PIN 32

// ====== Batas Asap ======
int smokeThreshold = 200; // bisa diubah sesuai kalibrasi MQ2

WiFiClientSecure client;

void sendTelegramMessage(String message)
{
  if (WiFi.status() == WL_CONNECTED)
  {
    HTTPClient https;
    client.setInsecure(); // nonaktifkan SSL certificate check
    String url = "https://api.telegram.org/bot" + botToken + "/sendMessage?chat_id=" + chatID + "&text=" + message;

    https.begin(client, url);
    int httpCode = https.GET();
    if (httpCode > 0)
    {
      Serial.println("Telegram message sent");
    }
    else
    {
      Serial.println("Error sending message");
    }
    https.end();
  }
}

void setup()
{
  Serial.begin(115200);
  pinMode(MQ2_PIN, INPUT);
  pinMode(BUZZ_PIN, OUTPUT);

  // Koneksi WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

void loop()
{
  int smokeValue = analogRead(MQ2_PIN);

  Serial.print("Asap: ");
  Serial.println(smokeValue);
  delay(200);

  if (smokeValue > smokeThreshold)
  {
    sendTelegramMessage("⚠️ Peringatan! Terdeteksi ASAP di ruangan.");
    digitalWrite(BUZZ_PIN, HIGH);
    delay(5000); // jeda biar tidak spam
  }

  digitalWrite(BUZZ_PIN, LOW);
}