#include <WiFi.h>
#include <LiquidCrystal_I2C.h>

const char* ssid = "Wokwi-GUEST";
const char* pass = "";
int LED_PIN = 13;

#define I2C_ADDR 0x27
#define LCD_COLUMNS 20
#define LCD_LINES 4

LiquidCrystal_I2C lcd(I2C_ADDR, LCD_COLUMNS, LCD_LINES);

void setup(){
  lcd.init();
  lcd.backlight();

  WiFi.mode(WIFI_STA);
  lcd.setCursor(0,0);
  lcd.println("SCANING WiFi...");
  int networkFound = WiFi.scanNetworks();

  if (networkFound == 0) {
    lcd.setCursor(0, 1);
    lcd.print("Tidak ada WiFi");
  } else {
    lcd.setCursor(0, 1);
    lcd.print(networkFound);
    lcd.setCursor(2, 1); 
    lcd.print(" Wifi yang terdeteksi:");

    for (int i = 0; i < networkFound; ++i) {
      lcd.setCursor(0, 2);
      lcd.print(i + 1);
      lcd.setCursor(2, 2);
      lcd.print(":");
      lcd.setCursor(4, 2);
      lcd.print(WiFi.SSID(i));
      lcd.setCursor(0, 3);
      lcd.print("Signal : ");
      lcd.setCursor(9, 3);
      lcd.print(WiFi.RSSI(i));
      lcd.setCursor(15, 3);
      lcd.print(" dbm");
    }
    connectToWifi(ssid, pass);
  }

}

void loop(){

}

void connectToWifi(const char* ssid, const char* pass) {
  delay(1000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.println("MENYAMBUNGKAN WIFI...");
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    lcd.setCursor(0, 1);
    Serial.println("GAGAL TERHUBUNG, COBA LAGI....");
  }

  lcd.setCursor(0, 1);
  lcd.println("TERHUBUNG!!!");
  lcd.setCursor(0, 2);
  lcd.print("ALamat IP : ");
  lcd.setCursor(0, 3);
  lcd.println(WiFi.localIP());

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
}
