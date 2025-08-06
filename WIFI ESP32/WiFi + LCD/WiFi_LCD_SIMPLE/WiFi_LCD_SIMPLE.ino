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
    lcd.print("Wifi Detected");
    connectToWifi(ssid, pass);
  }

}

void loop(){
  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("Selamat Datang");

  delay(300);
  lcd.clear();
  lcd.setCursor(3, 1);
  lcd.print("Selamat Datang");

  delay(300);
  lcd.clear();
  lcd.setCursor(3, 2);
  lcd.print("Selamat Datang");

  delay(300);
  lcd.clear();
  lcd.setCursor(3, 3);
  lcd.print("Selamat Datang");

  delay(300);
}

void connectToWifi(const char* ssid, const char* pass) {
  delay(1000);
  lcd.setCursor(0, 2);
  lcd.println("MENYAMBUNGKAN WIFI..");
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    lcd.setCursor(0, 3);
    Serial.println("Gagal, try again");
  }

  lcd.setCursor(0, 3);
  lcd.println("TERHUBUNG!!!!!!!");

  delay(5000);

  loop();
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
}
