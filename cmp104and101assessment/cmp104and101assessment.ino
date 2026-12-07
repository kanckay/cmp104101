#include <Streaming.h>
#include <iostream>
#include <string>
#include <sstream>

// rtc
// VCC and GND connected to breadboard VCC and GND lines, F27 and F28 respectively - (SCL F25 pin D1, SCA F26 pin D2 )
#include <DS3231.h>
#include <Wire.h>
DS3231 rtc;
bool century = false;
bool h12Flag; 
bool pmFlag;



void setDateAndTime() {
  rtc.setClockMode(false);  // 24 hour setting
  rtc.setYear(26);
  rtc.setMonth(12);
  rtc.setDate(06);
  rtc.setHour(18);
  rtc.setMinute(48);
  rtc.setSecond(0);
}

// adafruit
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
// adafruit i2c
#define OLED_RESET -1
#define OLED_SCREEN_I2C_ADDRESS 0x3C
#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// bit map - moon
const unsigned char myBitmap[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xF0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFF, 0xFC, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xFF, 0xFE, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x07, 0xFF, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x01, 0xFF, 0x80, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x7F, 0xC0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xC0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xE0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xE0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xF0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xF0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xF0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xF0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xF0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xF0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xF0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xE0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x7F, 0xE0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0xFF, 0xC0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1E, 0x03, 0xFF, 0xC0, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xFF, 0xFF, 0x80, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xFF, 0xFF, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xFF, 0xFE, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFF, 0xFC, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0xF0, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

// 7 seg

#include <TM1638plus.h>
#define STROBE_TM D5     // strobe = GPIO connected to strobe line of module
#define CLOCK_TM D6      // clock = GPIO connected to clock line of module
#define DIO_TM D7        // data = GPIO connected to data line of module
bool high_freq = false;  //default false, If using a high freq CPU > ~100 MHZ set to true.
// Constructor object (GPIO STB , GPIO CLOCK , GPIO DIO, use high freq MCU)
TM1638plus tm(STROBE_TM, CLOCK_TM, DIO_TM, high_freq);

// class alarm start

class Alarm{
  
  private:
    int hour; // to set hour
    int minute; // to set minute
    String message; // setting message
    int buzzer_state = HIGH; // initialising buzzer as off
    bool ledturn = false; //variable to switch between 7 seg led settings

  public:
    bool active = false;
    bool turnOff = false;
    bool gonOff = false;
    bool swtch = false; // true = on, false = off - big switch for reading functions of indiviual alarm objects
    

    Alarm(){ // alarm contrsuctor
      hour = 25;
      minute = 61;
      message = "Empty Alarm";
      active = false; // used to indicate if an alarm is set to go off
      gonOff = false; // used to indicate if an alarm is making noise
      turnOff = false; // when s3 is pressed button is true, turns off the buzzer
      swtch = false;
      
    }

    ~Alarm(){ // alarm decontructor
      Serial.println("Object destroyed\n");
    }

    void setHour() {
      // check if the hour is valid

      int setting = 0;
      Serial.println("Enter the hour you would like to change the alarm to: ");
      while (Serial.available() == 0){}; // pauses the program and waits for user input
      setting = Serial.parseInt(); 

      while (setting < rtc.getHour(h12Flag, pmFlag) || setting > 24 || setting < 0) { // while entered value is smaller than current time or larger than 24

        Serial.println("\n Please enter a valid time. ");
        Serial.println("Enter the hour you would like to change the alarm to: ");
        while (Serial.available() == 0){}; // pauses the program and waits for user input
        setting = Serial.parseInt(); 

      }

      
      hour = setting; // set input to entered value
      Serial.println(int(hour)); // prints entered value
      Serial.println("Set.");
      Serial.println(" ");
    }

    void setMinute() {

        // check if the minute is valid
        int setting = 0;
        Serial.println("Enter the minute you would like to change the alarm to: ");
        while (Serial.available() == 0){};
        setting = Serial.parseInt();

        while (setting < rtc.getMinute() && hour == rtc.getHour(h12Flag, pmFlag) || setting > 60 || setting < 0) { // loop until the user enters a value within range

          Serial.println("Please enter a valid time");
          Serial.println("Enter the miunte you would like to change the alarm to: ");
          while (Serial.available() == 0){}; // halts the program until user input
          setting = Serial.parseInt();

        }
            

        

        minute = setting; // set input to entered value 
        Serial.println(int(minute));
        Serial.println("Set.");
        Serial.println(" ");

    }

    void setMessage() {

        Serial.println("Enter your message: ");
        while (Serial.available() == 0){}; // halts the program for user input 
        message = Serial.readString();
        Serial.println("Set."); 
        Serial.println(" ");

    }

    void displayAlarm() {
        Serial.println(""); // blank space

        Serial.print((int)hour); // print time of alarm
        Serial.print(":");
        Serial.println((int)minute);

        Serial.print("'"); // print message of alarm
        Serial.print((String)message);
        Serial.println("'");

    }

    void timeTillAlarm() { // used to calculate time until alarm
        int hourstill = hour - rtc.getHour(h12Flag, pmFlag); 
        int minutestill = minute - rtc.getMinute();
        if (hourstill > 0 && minute < rtc.getMinute()){

          minutestill = 60 - rtc.getMinute() + minute; 
          
        }
        if (hourstill > 0 && minute > rtc.getMinute()){

          minutestill = rtc.getMinute() - minute;
          

        }


        Serial.print((int)hourstill);
        Serial.print(" hours and ");
        Serial.print((int)minutestill);
        Serial.println(" minutes until this alarm.");
        Serial.println(" ");

    }
    
    void alarmSound(){

      buzzer_state = !buzzer_state; // switches buzzer state to low or high depending on the previous state
      digitalWrite(LED_BUILTIN, buzzer_state);
      Serial.println((String)message);
      Serial.print((int)hour);
      Serial.print(":");
      Serial.println((int)minute);
      Serial.println(" ");
      
      

      if (ledturn == false){
        tm.setLEDs(0xAA); 

      }
      else if(ledturn == true){
        tm.setLEDs(0x155);
      }
      
      ledturn = !ledturn;
    
 
      
    }

    void alarmQuiet(){

      digitalWrite(LED_BUILTIN, HIGH); // turn off buzzer
      tm.setLEDs(0x00); // turn off LED


    }


    void checkScheduleandSound(){

      if (swtch == true){

        if (rtc.getHour(h12Flag, pmFlag) == hour && rtc.getMinute() == minute && turnOff == false){
          gonOff = true; // tells the program the buzzer is going off
          alarmSound(); // turnms the buzzer and leds on
        }
        else if (rtc.getMinute() > minute || turnOff == true || rtc.getMinute() == 0 && minute == 59){
          gonOff = false; // tells the program the buzzer is off

        }
      }
        
        
      
    }


};

  
// alarm array and var for setup
Alarm a1;
Alarm a2;
Alarm a3;
Alarm alarms[3] = {a1, a2, a3}; // array to store alarms


 // Class Alarm end
 // https://www.youtube.com/watch?v=GpsP5zySI_A&t=1612s - Serial.avalible, Serial.parseInt
 

void setup() {

  Wire.begin();
  Serial.begin(115200);
  tm.displayBegin(); // 7 seg (VCC and GND connected to breadboard VCC and GND lines (connected to wemos pin GND and 5V))

  // Buzzer (1E, 4E Breadboard, D4 Pin)
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);


  // welcome
  Serial.println("\nWelcome to my presentation!");

  // -- OLED -------------  breadboard (J14, J15, J16, J17) Connected Breadboard Ground and VCC Pins
  //                        DIO D7, CLK D6, STB D5
  display.begin(SSD1306_SWITCHCAPVCC, OLED_SCREEN_I2C_ADDRESS);
  display.display();
  delay(2000);
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(4);  // - a line is 21 chars in this size
  display.setTextColor(WHITE);

  // setDateAndTime(); // commented out to not set date and time again

}



void displayAllDetails(){

  for (int i = 0; i < 3; i++ ){ // loops through each object that is set to alarm and displays their details
    if (alarms[i].active == true){
      alarms[i].displayAlarm();
      alarms[i].timeTillAlarm();
    }
    
  }

}

void AlarmSystemSetUp(){ // after button two is pressed function is called for user to set alarm info
  
  Serial.println("What would you like to do?");
  Serial.println("Set an alarm, View all alarms, Change exsisting alarm details (1, 2, 3)");
  int choice = 0; // variable to direct cases
  int choice2 = 0; // variable for case 3
  static int numAlarm = 0; // number of alarms set

  while (Serial.available() == 0){}; // pauses the program until user input
  choice = Serial.parseInt(); 
  
  switch (choice) {
    case 1: 

      if (numAlarm <= 3){
        alarms[numAlarm].setHour();
        alarms[numAlarm].setMinute(); 
        alarms[numAlarm].setMessage();
        alarms[numAlarm].active = true;
        alarms[numAlarm].swtch = true;
        numAlarm = numAlarm + 1;
      }
      else{
        Serial.println("The maximum amount of alarms have been entered");
        Serial.println("");
      }
      
      break;

    case 2: 
      if (numAlarm == 0){
        Serial.println("There are no current alarms to display");
      }
      else{
        displayAllDetails();
      }
      break;

    case 3:
        if (numAlarm == 0){
          Serial.println("There are no current alarms to change");
        }
        else{
          Serial.println("Pick which Alarm to change (1, 2, 3)");
          displayAllDetails();
          
          while (Serial.available() == 0){};
          choice2 = Serial.parseInt();
          while (choice2 == 0 || choice2 > 3 || choice2 > numAlarm){ // while user input is outside of range 
            Serial.println("Please enter a number within range.");
            while (Serial.available() == 0){};
            choice2 = Serial.parseInt();
          }
          alarms[choice2-1].setHour();
          alarms[choice2-1].setMinute(); 
          alarms[choice2-1].setMessage();
          alarms[choice2-1].active = true;
          alarms[choice2-1].swtch = true;
          alarms[choice2-1].turnOff = false;
        }

        break;
        
    default: Serial.println("Please press button two again and enter numbers within the mention.");
  }
}


int convertArrtoInt(int a, int b, int c) { // used to convert a string of numbers into a single integer

    int clock = 0; // initializing return value;

    int displayDate[3] = { a, b, c };
    std::stringstream intarray; // declare new variable to store converted date

    for (int i : displayDate) {
        intarray << i; // loop through array and assign char into length of displayDate
    }
    intarray >> clock;
    return clock;

    // https://www.w3schools.com/cpp/ref_sstream_stringstream.asp - stringstream
}



  // for the display. If value is smaller than 10, add a zero before number
void findUseForZero(int* a) {

  if (*a < 10) {
    display << "0" << *a; 
  } else {
    display << *a; 
  }
}



void loop(){  

  static byte buttons; // stores the byte value of the button pressed 
  static bool byteReadZero = true; // button 1
  static bool byteReadZeroTwo = true; // button 2
  static int but_set = 0; // variable used to set a setting changing when 7Seg S1 is pressed 
  static unsigned long interval1_previous = millis();  // variable for first interval

  // https://www.youtube.com/watch?v=GoPZhJkL0FM - static variables


  // setting up 7 seg
  buttons = tm.readButtons(); 
  int date = rtc.getDate();
  if (rtc.getMonth(century) < 10) {
    date = date * 10; // adds a zero automatically behind the date when the month is smaller than 10 to make it look natural on the 7 seg
  }
  int hour = rtc.getHour(h12Flag, pmFlag);
  int minute = rtc.getMinute();

  if (rtc.getMinute() < 10) {
    hour = hour * 10; // adds a zero automatically behind the hour when the minute is smaller than 10 to make it look natural on the 7 seg
  }
  if (rtc.getSecond() < 10) {
    minute = minute * 10; // adds a zero automatically behind the minute when the second is smaller than 10 to make it look natural on the 7 seg
  }
  


  // reading button s1 on 7 seg to change a variable every time its pressed
  buttons = tm.readButtons(); // reads which button is pressed 1 through 8
  static int modPressed = 0; // variable that will be added to every time the button s1 is pressed

  if(buttons > 0){
    tm.setLEDs(0x1FF);
  }

  if (buttons == 1 && byteReadZero == true){ 
    if (modPressed % 2 == 0){
      but_set = 1; // setting for 7seg displays time
    }
    else{
      but_set = 0; // setting for 0led displays time
    }
    modPressed = modPressed + 1; // adds one to current value
    byteReadZero = false; // makes sure nothing in the if is executed twice but disabling it after the button is pressed once 
  }
  if (buttons == 0){
    byteReadZero = true; // while the button is released, sets variable to true, allowing an input to be read for the next time it is pressed
  }  
  

  if (buttons == 2 && byteReadZeroTwo == true){
    AlarmSystemSetUp(); //Sends alarm set up to serial monitor when button is pressed 
    byteReadZeroTwo = false;
  }
  if (buttons == 0){
    byteReadZeroTwo = true; // while the button is released, sets variable to true, allowing an input to be read for the next time it is pressed
  }  

  if (buttons == 4){ // when button s3 is pressed
    for (int i = 0; i < 3; i++){
      if (alarms[i].gonOff == true){
        alarms[i].turnOff = true;
        alarms[i].swtch = false;
        alarms[i].alarmQuiet(); // calls function when button pressed, silences alarm
      }

    }
  }
  
  
   
  
  // 7 seg set up done
  
  // displaying clock on oled and 7seg
  int clock;

  if (but_set == 0){
    // converting array to printable date
    clock = convertArrtoInt(date, rtc.getMonth(century), 2000 + rtc.getYear());
  }

  else{
    // converting array to printable time
    clock = convertArrtoInt(hour, minute, rtc.getSecond() * 100);
  }


  unsigned long interval2_current = millis(); // initializing millis variables to allow simultaneous execution

  if (interval2_current - interval1_previous > 1000){ // execute every 1 second

    for (int i = 0; i < 3; i++){
      alarms[i].checkScheduleandSound();
    }
    

    // displaying on 7seg
      tm.reset();
      tm.displayIntNum(clock, true);  // true pushes a zero to the end if the hour is one digit, how useful!
      
      int d_hour = rtc.getHour(h12Flag, pmFlag);
      int d_minute = rtc.getMinute();
      int d_second = rtc.getSecond();
      int d_date = rtc.getDate();
      int d_year = rtc.getMonth(century);
      
      
    if (but_set == 0){ // displays time on oled and date on 7 seg

      display.clearDisplay();
      display.setCursor(0, 0);
      display.setTextSize(4);
      findUseForZero(&d_hour); // before displaying hour finds if its less than ten
      display.setTextSize(1);
      display << "\n\n\n\n";

      display.setTextSize(4);
      findUseForZero(&d_minute); // before displaying minute finds if its less than ten
      display.setTextSize(2);
      findUseForZero(&d_second); // before displaying second finds if its less than ten

      if (rtc.getHour(h12Flag, pmFlag) < 17) {
        // draw sun
        display.fillCircle(100, 50, 5, WHITE);     // x, y, radius
        display.drawLine(90, 45, 110, 55, WHITE);  // start (x1, y1) end (x2, y2)
        display.drawLine(110, 45, 90, 55, WHITE);
        display.drawLine(100, 40, 100, 60, WHITE);
      } 
      else {
        display.drawBitmap(0, 0, myBitmap, 128, 64, SSD1306_WHITE);
        // draw moon
      }
    }
    else { // displays date on oled and time on 7 seg
      
      display.clearDisplay();
      display.setCursor(0, 0);
      display.setTextSize(4);
      findUseForZero(&d_date);
      display << "/";
      findUseForZero(&d_year);
      display << "\n";
      display.setTextSize(2);
      display << rtc.getYear() + 2000; 
    }

    interval1_previous = interval2_current; // restarts milli timer 

  }
  display.display(); // display everything 



  // oled display done


}









