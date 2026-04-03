#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

constexpr int PIN_CLK = 33;
constexpr int PIN_DT  = 32;
constexpr int PIN_SW  = 25;
constexpr int I2C_SDA = 21;
constexpr int I2C_SCL = 22;

LiquidCrystal_I2C lcd(0x27, 16,2);

int dataRPM;
int dataDay;
int dataHour;
int dataMinute;
int dataSecond;
int confirmSendingData = 1;
int data[6] = {dataRPM, dataDay, dataHour, dataMinute, dataSecond, confirmSendingData};
int sendRPM = 0;
unsigned long sendDuration = 0;
int sendConfirmSendingData = 0;

// variabel for conversion time to ms
unsigned long totalMs = 0;
unsigned long durationMs;

int counter = 0;

int lastCLK;

//Variabel for handling lcd
unsigned long lastSend = 0;
unsigned long displayLCD = 0;
unsigned long displayLCDRPM = 0;
unsigned long countdownSeconds;
unsigned long lastCountdownTick = 0;
int thisOnlyOnce = 1;
unsigned long forThisOnlyOnce = 0;

//condition
int settingMode = 1;
int settingModeForLCD = 1;

HardwareSerial mySerial(2); // UART2

void sendData() {
  mySerial.print("<");     // start marker
  mySerial.print(sendRPM); // RPM
  mySerial.print(",");
  mySerial.print(sendDuration); //Day
  mySerial.print(",");
  mySerial.print(sendConfirmSendingData); //Confirm sending dara
  mySerial.println(">");   // end marker
}

unsigned long toMilliseconds(
  unsigned int days,
  unsigned int hours,
  unsigned int minutes,
  unsigned int seconds
) {

  totalMs += static_cast<unsigned long>(days)    * 24UL * 60UL * 60UL * 1000UL;
  totalMs += static_cast<unsigned long>(hours)   * 60UL * 60UL * 1000UL;
  totalMs += static_cast<unsigned long>(minutes) * 60UL * 1000UL;
  totalMs += static_cast<unsigned long>(seconds) * 1000UL;

  return totalMs;
}

void setup() {
  Serial.begin(115200);
  mySerial.begin(9600, SERIAL_8N1, 16, 17);
  lcd.init(I2C_SDA, I2C_SCL);
  lcd.backlight();

  pinMode(PIN_CLK, INPUT_PULLUP);
  pinMode(PIN_DT, INPUT_PULLUP);
  pinMode(PIN_SW, INPUT);

  lastCLK = digitalRead(PIN_CLK);
}

void loop() {
  // -------- Rotary encoder --------
  int currentCLK = digitalRead(PIN_CLK);

  if (currentCLK != lastCLK) {
    if (digitalRead(PIN_DT) != currentCLK) {
      counter++;    // clockwise
    } else {
      counter--;    // counter-clockwise
    }
    //Mapping rotary for RPM
    if (settingMode == 1) {
      if (counter < 0) {
        counter = 200;
      }
      else if (counter > 200) {
        counter = 1;
      }

    }
    //Mapping rotary for Day
    else if (settingMode == 2) {
      if (counter < 0) {
        counter = 31;
      }
      else if (counter > 31) {
        counter = 0;
      }
    }
    else if (settingMode == 3) {
      if (counter < 0) {
        counter = 24;
      }
      else if (counter > 24) {
        counter = 0;
      }
    }
    //Mapping rotary for Hour, Minute, and Second
    else if (settingMode == 4 || settingMode == 5) {
      if (counter < 0) {
        counter = 59;
      }
      else if (counter > 59) {
        counter = 0;
      }
    }

    Serial.print("Encoder: ");
    Serial.println(counter);
  }

  lastCLK = currentCLK;

  // -------- Button (SW) --------
  int buttonState = digitalRead(PIN_SW);




  //Store RPM data
  if (buttonState == HIGH && settingMode == 1) {
    Serial.println("Button pressed");
    data[0] = counter;
    sendRPM = counter;
    counter = 0;
    settingMode = 2;
    delay(250);
  }
  //Store Day data
  else if (buttonState == HIGH && settingMode == 2) {
    Serial.println("Button pressed");
    data[1] = counter;
    counter = 0;
    settingMode = 3;
    delay(250);
  }
  //Store Hour data
  else if (buttonState == HIGH && settingMode == 3) {
    Serial.println("Button pressed");
    data[2] = counter;
    counter = 0;
    settingMode = 4;
    delay(250);
  }
  //Store Minute data
  else if (buttonState == HIGH && settingMode == 4) {
    Serial.println("Button pressed");
    data[3] = counter;
    counter = 0;
    settingMode = 5;
    delay(250);
  }
  //Store Second data
  else if (buttonState == HIGH && settingMode == 5) {
    Serial.println("Button pressed");
    data[4] = counter;
    sendConfirmSendingData = 10;
    counter = 0;
    settingMode = 6;
    delay(250);
  }
  //Confirm send data
  else if (settingMode == 6){
    data[5] = 10;
    counter = 0;
    settingMode = 7;
    delay(250);
    durationMs = toMilliseconds(data[1], data[2], data[3], data[4]);
    sendDuration = durationMs;
  }

  if (millis() - displayLCDRPM > 100) {
    //Setting RPM
    if (settingMode == 1){
      lcd.setCursor(0,0);
      lcd.print("Set RPM");
      lcd.setCursor(0,1);
      lcd.print("    ");
      lcd.setCursor(0,1);
      lcd.print(counter);
    }
    //Setting Day
    else if(settingMode == 2){
      lcd.setCursor(0,0);
      lcd.print("Set Duration");
      lcd.setCursor(0,1);
      lcd.print("  ");
      if (counter == 0) {
        lcd.setCursor(0,1);
        lcd.print("00-00-00-00");
      }
      if (counter != 0) {
        lcd.setCursor(0,1);
        lcd.print(counter);
      }
    }
    //Setting Hour
    else if(settingMode == 3){
      lcd.setCursor(3,1);
      lcd.print("  ");
      if (counter == 0) {
        lcd.setCursor(3,1);
        lcd.print("00");
      }
      if (counter != 0) {
        lcd.setCursor(3,1);
        lcd.print(counter);
      }
    }
    //Setting Minute
    else if(settingMode == 4){
      lcd.setCursor(6,1);
      lcd.print("  ");
      if (counter == 0) {
        lcd.setCursor(6,1);
        lcd.print("00");
      }
      if (counter != 0) {
        lcd.setCursor(6,1);
        lcd.print(counter);
      }
    }
    //Setting Second
    else if(settingMode == 5){
      lcd.setCursor(9,1);
      lcd.print("  ");
      if (counter == 0) {
        lcd.setCursor(9,1);
        lcd.print("00");
      }
      if (counter != 0) {
        lcd.setCursor(9,1);
        lcd.print(counter);
      }

    }
    //Countdown
    else if (settingMode == 7) {

        if (thisOnlyOnce == 1) {
          countdownSeconds = sendDuration / 1000;
          thisOnlyOnce = 0;
          delay(250);
        }



      unsigned long temp = countdownSeconds;

      unsigned long d = temp / 86400;
      temp %= 86400;

      unsigned long h = temp / 3600;
      temp %= 3600;

      unsigned long m = temp / 60;
      unsigned long s = temp % 60;
      // Serial.print("ms: ");
      // Serial.println(sendDuration);
      // Serial.print("s: ");
      // Serial.println(countdownSeconds);
      // Serial.print("day: ");
      // Serial.println(d);
      // Serial.print("hour: ");
      // Serial.println(h);
      // Serial.print("minute: ");
      // Serial.println(m);
      // Serial.print("second: ");
      // Serial.println(s);

      lcd.setCursor(0,0);
      lcd.print("Countdown     ");

      lcd.setCursor(0,1);
      if (d < 10) lcd.print("0");
      lcd.print(d);
      lcd.print("-");

      if (h < 10) lcd.print("0");
      lcd.print(h);
      lcd.print("-");

      if (m < 10) lcd.print("0");
      lcd.print(m);
      lcd.print("-");

      if (s < 10) lcd.print("0");
      lcd.print(s);


    }
    displayLCDRPM = millis();
  }

  if (settingMode == 7 && countdownSeconds > 0) {
    if (millis() - lastCountdownTick >= 1000) {
      countdownSeconds--;
      lastCountdownTick = millis();
      Serial.println("tes");
    }
  }



  // -------- Send counter to ESP8266 --------
  if (millis() - lastSend > 50 && settingMode == 7) {
    Serial.print("<");     // start marker
    Serial.print(sendRPM);
    Serial.print(",");
    Serial.print(sendDuration);
    Serial.print(",");
    Serial.print(sendConfirmSendingData); //Hour
    Serial.println(">");   // end marker
    sendData();
    lastSend = millis();
  }
}
