#include <Wire.h>
#include <Servo.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_INA219.h>
#include <DHT.h>
#include <BH1750.h> 

#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_INA219 ina219;

#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

Servo myServo;
const int SERVO_PIN = 9;

BH1750 sensorStanga(0x23);  
BH1750 sensorDreapta(0x5C);

int luxStanga = 0;
int luxDreapta = 0;
int currentAngle = 90;

unsigned long lastDHTRead = 0;
float temperatura = 0;
float tensiune_V = 0;
float curent_mA = 0;
float putere_W = 0;

const int NIGHT_THRESHOLD = 10; // pragul in care sis intra in stand-by

void setup() {
  Serial.begin(9600);
  Wire.begin();
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Eroare OLED"));
    for(;;);
  }
  
  ina219.begin();
  dht.begin();
  myServo.attach(SERVO_PIN);
  myServo.write(90);

  if (sensorStanga.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, 0x23)) {
    Serial.println(F("Senzor Stanga OK"));
  } else {
    Serial.println(F("Eroare Senzor Stanga"));
  }
  
  if (sensorDreapta.begin(BH1750::CONTINUOUS_HIGH_RES_MODE, 0x5C)) {
    Serial.println(F("Senzor Dreapta OK"));
  } else {
    Serial.println(F("Eroare Senzor Dreapta"));
  }
  
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(10, 20);
  display.println(F("TRACKER"));
  display.setCursor(20, 40);
  display.println(F("SOLAR"));
  display.display();
  delay(2000);
}

void loop() {
  // Citim nivelul de lumină in Lux (valori intre 0 și 65535)
  luxStanga = sensorStanga.readLightLevel();
  luxDreapta = sensorDreapta.readLightLevel();
  
  int difference = luxStanga - luxDreapta;
  
  const int THRESHOLD = 50; 
  const int STEP = 1; 
  
  if (abs(difference) < THRESHOLD) {
  }
  else if (difference > THRESHOLD) {
    if (currentAngle > 0) {
      currentAngle -= STEP;
    }
  }
  else if (difference < -THRESHOLD) {
    if (currentAngle < 180) {
      currentAngle += STEP;
    }
  }
  
  myServo.write(currentAngle);
  
  if (millis() - lastDHTRead >= 2000) {
    lastDHTRead = millis();
    
    temperatura = dht.readTemperature();
    tensiune_V = ina219.getBusVoltage_V();
    curent_mA = ina219.getCurrent_mA();
    putere_W = tensiune_V * (curent_mA / 1000.0);
  }
  
  if (luxStanga < NIGHT_THRESHOLD && luxDreapta < NIGHT_THRESHOLD) {
    display.ssd1306_command(SSD1306_DISPLAYOFF);
  } else {
    display.ssd1306_command(SSD1306_DISPLAYON);  
    displayInfo(); 
  }
  
  delay(15); 
}

void displayInfo() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  
  display.setCursor(0, 0);
  display.print(F("T:"));
  if (isnan(temperatura)) {
    display.print(F("--C"));
  } else {
    display.print(temperatura, 0);
    display.print(F("C"));
  }
  
  display.setCursor(75, 0);
  display.print(F("Unghi:"));
  display.print(currentAngle);
  //display.print(F("°"));
  
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);
  
  display.setCursor(0, 14);
  display.print(F("L:"));
  display.print(luxStanga);
  display.print(F("lx R:"));
  display.print(luxDreapta);
  display.print(F("lx"));
  
  display.drawLine(0, 24, 128, 24, SSD1306_WHITE);
  
  display.setCursor(0, 30);
  display.print(F("Tensiune: "));
  display.print(tensiune_V, 2);
  display.print(F("V"));
  
  display.setCursor(0, 40);
  display.print(F("Curent: "));
  display.print(curent_mA, 0);
  display.print(F("mA"));
  
  display.setCursor(0, 50);
  display.print(F("Putere: "));
  display.print(putere_W, 2);
  display.print(F("W"));
  
  display.display();
}

