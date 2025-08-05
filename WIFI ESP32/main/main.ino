#include <WiFi.h>

const char* ssid = "Wokwi-GUEST";
const char* pass = "";
int LED_PIN = 13;

void setup(){
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
   
  Serial.println("SCANING WiFi...");
  int networkFound = WiFi.scanNetworks();

  if (networkFound == 0) {
    Serial.println("Tidak ada WiFi");
  } else {
    Serial.print(networkFound);
    Serial.println(" Wifi yang terdeteksi:");

    for (int i = 0; i < networkFound; ++i) {
      Serial.print(i + 1);
      Serial.print(" : ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" (Signal : ");
      Serial.print(WiFi.RSSI(i));
      Serial.println(" dbm)");
      Serial.println("============");
    }

    connectToWifi(ssid, pass);
  }

}

void loop(){

}

void connectToWifi(const char* ssid, const char* pass) {
  Serial.println("MENYAMBUNGKAN WIFI...");
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("GAGAL TERHUBUNG, COBA LAGI....");
  }

  Serial.println("TERHUBUNG!!!");
  Serial.print("ALamat IP : ");
  Serial.println(WiFi.localIP());

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
}
