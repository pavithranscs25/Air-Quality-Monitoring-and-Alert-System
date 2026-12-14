#include <LiquidCrystal.h>

// LCD CONNECTIONS
// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// PIN DEFINITIONS
int mq135Pin = A0;
int ledPin = 8;
int buzzerPin = 7;

// Threshold for analog sensor reading
int THRESHOLD = 300;

int airQualityValue = 0;

void setup()
{
    // Set output pins
    pinMode(ledPin, OUTPUT);
    pinMode(buzzerPin, OUTPUT);

    // Initialize LCD
    lcd.begin(16, 2);

    // Initialize Serial Monitor
    Serial.begin(9600);

    lcd.setCursor(0, 0);
    lcd.print("AIR QUALITY");
    lcd.setCursor(0, 1);
    lcd.print("MONITORING...");
    
    delay(2000);
    lcd.clear();
}

void loop()
{
    // STEP 1: Read analog value from MQ135
    airQualityValue = analogRead(mq135Pin);

    // STEP 2: Display sensor reading
    Serial.print("Air Value:");
    Serial.println(airQualityValue);

    // STEP 3: Check air quality
    if (airQualityValue > THRESHOLD)
    {
        // DANGER CONDITION
        digitalWrite(ledPin, HIGH);

        tone(buzzerPin, 2000);

        lcd.setCursor(0, 0);
        lcd.print("AIR QUALITY:    ");

        lcd.setCursor(0, 1);
        lcd.print("DANGER!         ");
    }
    else
    {
        // NORMAL CONDITION
        digitalWrite(ledPin, LOW);

        noTone(buzzerPin);

        lcd.setCursor(0, 0);
        lcd.print("AIR QUALITY:    ");

        lcd.setCursor(0, 1);
        lcd.print("GOOD            ");
    }

    // Delay before next reading
    delay(500);
}