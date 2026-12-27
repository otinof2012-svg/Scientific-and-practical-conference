#include <Wire.h>
#include <LCD_1602_RUS.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_HTU21DF.h>

// Адрес 0x27 (или 0x3F), 16 символов, 2 строки
LCD_1602_RUS lcd(0x27, 16, 2);

Adafruit_BMP280 bmp;
Adafruit_HTU21DF htu = Adafruit_HTU21DF();

bool showFirstScreen = true;

void setup() {
  Wire.begin();
  lcd.begin();      // Заменили lcd.init() на lcd.begin()
  lcd.backlight();

  if (!bmp.begin(0x76)) {
    lcd.setCursor(0, 0);
    lcd.print("Ошибка BMP280");
    while (1);
  }
  if (!htu.begin()) {
    lcd.setCursor(0, 0);
    lcd.print("Ошибка HTU21D");
    while (1);
  }
}

void loop() {
  lcd.clear();

  if (showFirstScreen) {
    // Экран 1: HTU21D
    lcd.setCursor(0, 0);
    lcd.print("Темп:  ");
    lcd.print(htu.readTemperature(), 1);
    lcd.print((char)223);
    lcd.print("C");

    lcd.setCursor(0, 1);
    lcd.print("Влажн: ");
    lcd.print(htu.readHumidity(), 1);
    lcd.print(" %");
  } else {
    // Экран 2: BMP280
    float pressMM = bmp.readPressure() * 0.00750062;

    lcd.setCursor(0, 0);
    lcd.print("Темп2: ");
    lcd.print(bmp.readTemperature(), 1);
    lcd.print((char)223);
    lcd.print("C");

    lcd.setCursor(0, 1);
    lcd.print("Давл:  ");
    lcd.print(pressMM, 0);
    lcd.print(" мм");
  }

  showFirstScreen = !showFirstScreen;
  delay(3000);
}
