#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define Pin_BUTTON 15
#define Pin_Buzzer 19
#define Wire1 35
#define Wire2 25
#define Wire3 14
#define Wire4 13
#define OLED_ADDR 0x3C
Adafruit_SSD1306 display(128, 64, &Wire, -1);

void CountdownTimer(int seconds); void wireSetup(); void checkWires(); void endGame();

int i;

void setup() 
{
  pinMode(OLED_ADDR, OUTPUT); // Initialize OLED address pin
  pinMode(Pin_BUTTON, INPUT); // Initialize button pin
  pinMode(Wire1, INPUT_PULLUP); // Initialize wires
  pinMode(Wire2, INPUT_PULLUP);
  pinMode(Wire3, INPUT_PULLUP);
  pinMode(Wire4, INPUT_PULLUP);
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(2);
  display.setCursor(5, 6);
  display.println("Bomb Time!");
  display.setCursor(10, 40);
  display.setTextSize(1);
  display.println("-Press The Button-");
  display.display();
}

void loop() 
{
  if (digitalRead(Pin_BUTTON) == LOW) 
  {
    display.clearDisplay(); // Clear the display buffer
    display.setTextSize(3); // Set text size to 2
    display.setCursor(1, 20); // Set cursor position
    display.println("Ready.?"); // Start message
    display.display();
    delay(700); // Wait for 1 second
    display.clearDisplay();
    display.setCursor(20, 20);
    display.setTextSize(3);
    display.println("Set...");
    display.display();
    delay(700);
    display.clearDisplay();
    display.setCursor(30, 20);
    display.setTextSize(3);
    display.println("Go!");
    delay(700);
    display.display(); // Show message
    CountdownTimer(30); // Start countdown from set seconds
    setup(); // Reset display after countdown
  }

}

void CountdownTimer(int seconds) 
{
  bool speedUp = true;
  delay(700);
  for (i = seconds; i >= 10; i--) 
  {
    display.clearDisplay(); // Clear the display buffer
    display.setTextSize(4); // Set text size to 4
    display.setCursor(38, 20); // Set cursor position
    display.println(i); // Display the countdown number
    display.display(); // Update the display
    tone(Pin_Buzzer, 3000);
    delay(100); // Beep for 0.3 seconds
    noTone(Pin_Buzzer);
    delay(900);
    while (speedUp == true) {
      if (digitalRead(Wire1) == HIGH)
      {
        i = i - 10; // Speed up countdown by 10 seconds
        if (i < 0) i = 0; // Ensure it doesn't go negative
        tone(Pin_Buzzer, 800); // Beep for 0.5 seconds
        delay(100);
        tone(Pin_Buzzer, 500);
        delay(100);
        noTone(Pin_Buzzer);
        speedUp = false;
        break;
      }
      else
      {
        break;
      }
    }
    if (digitalRead(Wire2) == HIGH)
    {
      display.clearDisplay();
      display.setTextSize(2);
      display.setCursor(1, 20);
      display.println("Disarmed!");
      display.display(); // Show "Disarmed!" message
      tone(Pin_Buzzer, 3000); // Beep for 0.5 seconds
      delay(200);
      tone(Pin_Buzzer, 4000);
      delay(200);
      tone(Pin_Buzzer, 3000); // Beep for 0.5 seconds
      delay(200);
      tone(Pin_Buzzer, 4000);
      delay(200);
      noTone(Pin_Buzzer);
      return; // Reset the game
    }
    else if (digitalRead(Wire4) == HIGH)
    {
      endGame(); return;
    }
    else 
    {
      
    }
    
  }
  for (i ; i >= 0; i--) 
  {
    display.clearDisplay(); // Clear the display buffer
    display.setTextSize(4); // Set text size to 4
    display.setCursor(50, 20); // Set cursor position
    display.println(i); // Display the countdown number
    display.display(); // Update the display
    tone(Pin_Buzzer, 3000);
    delay(200); // Beep for 0.3 seconds
    noTone(Pin_Buzzer);
    delay(800);
    while (speedUp == true) {
      if (digitalRead(Wire1) == HIGH)
      {
        i = i - 10; // Speed up countdown by 10 seconds
        if (i < 0) i = 0; // Ensure it doesn't go negative
        tone(Pin_Buzzer, 800); // Beep for 0.5 seconds
        delay(100);
        tone(Pin_Buzzer, 500);
        delay(100);
        noTone(Pin_Buzzer);
        speedUp = false;
        break;
      }
      else
      {
        break;
      }
    }
    if (digitalRead(Wire2) == HIGH)
    {
      display.clearDisplay();
      display.setCursor(1, 20);
      display.setTextSize(2);
      display.println("Disarmed!");
      display.display(); // Show "Disarmed!" message
      tone(Pin_Buzzer, 3000); // Beep for 0.5 seconds
      delay(200);
      tone(Pin_Buzzer, 4000);
      delay(200);
      tone(Pin_Buzzer, 3000); // Beep for 0.5 seconds
      delay(200);
      tone(Pin_Buzzer, 4000);
      delay(200);
      noTone(Pin_Buzzer);
      return; // Reset the game
    }
    else if (digitalRead(Wire4) == HIGH)
    {
      endGame(); return;
    }
    else 
    {
      
    }
  }
  endGame();
}

void endGame()
{
  display.clearDisplay();
  display.setTextSize(4);
  display.setCursor(5, 5);
  display.println("Game Over!");
  display.display(); // Show "Boom!" message
  tone(Pin_Buzzer, 1000); // Continuous beep
  delay(2000); // Wait for 2 seconds before resetting
  noTone(Pin_Buzzer);
  setup();
}

void checkWires()
{
  if (digitalRead(Wire1) == LOW)
  {
    i = i - 10; // Speed up countdown by 5 seconds
    if (i < 0) i = 0; // Ensure it doesn't go negative
    tone(Pin_Buzzer, 800); // Beep for 0.5 seconds
    delay(100);
    tone(Pin_Buzzer, 500);
    delay(100);
    noTone(Pin_Buzzer);
  }
  else if (digitalRead(Wire2) == LOW)
  {
    display.clearDisplay();
    display.setCursor(1, 5);
    display.setTextSize(1);
    display.println("Disarmed!");
    display.display(); // Show "Disarmed!" message
    tone(Pin_Buzzer, 2000); // Beep for 1 second
    delay(1000);
    noTone(Pin_Buzzer);
    setup(); // Reset the game
  }
  else if (digitalRead(Wire4) == LOW)
  {
    endGame();
  }
  else 
  {
    // No wire cut
  }
}