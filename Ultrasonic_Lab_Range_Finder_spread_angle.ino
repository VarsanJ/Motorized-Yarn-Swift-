#include <LiquidCrystal.h>
#include <DHT.h>

// Pin definitions
const int ECHO1 = 4;
const int TRIGGER1 = 5;
const int LED1 = 10;
const int LED2 = 11;
const int xD4 = 6;
const int xD5 = 7;
const int xD6 = 8;
const int xD7 = 9;
const int RS = 12;
const int EN = 13;
const int TEMPSIG = 3;

// Variables
float Xtime = 0;
float distance = 0;

// Objects
LiquidCrystal LCD(RS, EN, xD4, xD5, xD6, xD7);
DHT dht(TEMPSIG, DHT11);

// Manual pulseIn for Arduino Uno Q
unsigned long pulseIn(uint8_t pin, uint8_t state, unsigned long timeout = 1000000L) {
    unsigned long startMicros = micros();
    
    while (digitalRead(pin) == state) {
        if (micros() - startMicros > timeout) return 0;
    }
    
    while (digitalRead(pin) != state) {
        if (micros() - startMicros > timeout) return 0;
    }
    
    unsigned long pulseStart = micros();
    while (digitalRead(pin) == state) {
        if (micros() - startMicros > timeout) return 0;
    }
    
    return micros() - pulseStart;
}

// Function prototypes
void distanceF();
void information();

void setup() {
    Serial.begin(9600);
    
    pinMode(ECHO1, INPUT);
    pinMode(TRIGGER1, OUTPUT);
    pinMode(LED1, OUTPUT);
    pinMode(LED2, OUTPUT);

    LCD.begin(16, 2);
    dht.begin();
}

void loop() {
    distanceF();
    information();
}

void distanceF() {
    digitalWrite(TRIGGER1, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIGGER1, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIGGER1, LOW);
    
    Xtime = pulseIn(ECHO1, HIGH);
    
    distance = (Xtime * 0.034) / 2;
    
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
    
    if (distance < 20) {
        digitalWrite(LED1, HIGH);
        digitalWrite(LED2, HIGH);
    } else {
        digitalWrite(LED1, LOW);
        digitalWrite(LED2, LOW);
    }
    
    delay(1000);
}

void information() {
    LCD.clear();

    LCD.setCursor(0, 0);
    LCD.print("Dist: ");
    LCD.print(distance, 2);
    LCD.print(" cm ");

    float temperature = dht.readTemperature();
    LCD.setCursor(0, 1);
    LCD.print("Temp: ");
    LCD.print(temperature, 1);
    LCD.print(" C ");
}