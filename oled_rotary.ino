#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

// OLED Display parameters
#define i2c_Address 0x3c //initialize with the I2C addr 0x3C Typically eBay OLED's
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET -1    // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Rotary Encoder and button pins
#define CLK_PIN 4
#define DT_PIN 3
#define SW_PIN 0 
#define BK_PIN 1 
#define CN_PIN 2 
#include "knob.h"

int counter = 0;
bool back = false,con =false,debug = false;
int debounce = 100;


void setup() {
  Serial.begin(115200);
  Wire.begin(5,6);
  // Initialize OLED display
  if (! display.begin(i2c_Address, true)) { // Address 0x3C for 128x64
    Serial.println(F("SH110X allocation failed"));
    for (;;); // Don't proceed, loop forever
  }
  display.setTextColor(SH110X_WHITE);
  display.clearDisplay();
  display.setTextSize(1);

  // Setup pins as inputs
  pinMode(CLK_PIN, INPUT);
  pinMode(DT_PIN, INPUT);
  pinMode(SW_PIN, INPUT_PULLUP); // Uncomment if using push button
  pinMode(BK_PIN, INPUT_PULLUP); // Uncomment if using push button
  pinMode(CN_PIN, INPUT_PULLUP); // Uncomment if using push button
  ksetup();
  knob->clearCountValue();
}
 
 void loop() {
  static bool first_time  = true;
  if(first_time){
    knob->clearCountValue();
    update_display();
    first_time = false;
  }
  if(knob->getCountValue() != counter){
    counter = knob->getCountValue();
		Serial.print("Value: ");
		Serial.println(counter);
    update_display();
  }
  
  // Handle push button if used
  if (digitalRead(SW_PIN) == LOW) { // Button pressed
    Serial.println("Rotary Button Pressed!");
    // Add your button press logic here
    delay(debounce); // Debounce
    knob->clearCountValue();
    counter = knob->getCountValue();
    update_display();
   }
  if (digitalRead(BK_PIN) == LOW) { // Button pressed
    Serial.println("Back Button Pressed!");
    // Add your button press logic here
    delay(debounce); // Debounce
    back = !back; 
    debounce += 20;
    update_display();
   }
  if (digitalRead(CN_PIN) == LOW) { // Button pressed
    Serial.println("Con Button Pressed!");
    // Add your button press logic here
    delay(debounce); // Debounce
    con = !con; 
    update_display();
    debounce -= 20;
    if(debounce < 20)debounce = 20;
  }
	delay(500); 
}

void update_display(){
      // Update the display
    display.clearDisplay();
    display.setCursor(5, 5);
    display.print("Counter:");
    display.setCursor(65, 5); // Adjust position as needed
    display.print(counter);
    display.setCursor(5, 20);
    display.print("Back:");
    display.setCursor(65, 20); // Adjust position as needed
    display.print(back?"ON":"OFF");
    display.setCursor(5, 35);
    display.print("Confirm:");
    display.setCursor(65, 35); // Adjust position as needed
    display.print(con?"ON":"OFF");
    display.setCursor(90, 35); // Adjust position as needed
    display.print(debounce);
    int size = counter % 127;
    display.drawRect(63 - size / 2, 31 - size / 4, size, size / 2 , 1);
    display.drawRect(63 - size / 4, 31 - size / 8, size / 2, size / 4 , 1);
    display.display();

}