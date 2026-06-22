#include <esp_now.h>
#include <WiFi.h>

// กำหนดขาอินพุต
const int pin6 = 25; 
const int pin7 = 26;

// Motor Driver1
const int motor_in1  = 12;
const int motor_in2 = 13;
const int motor_in3 = 14;
const int motor_in4 = 27;
const int ENA = 21;
const int ENB = 2;

// Motor Driver2
const int actionMotor1 = 18; 
const int actionMotor2 = 19; 
const int actionMotor3 = 16;
const int actionMotor4 = 17;
const int ENA2 = 32;        
const int ENB2 = 33;

int motorSpeed = 130;  
int actionMotorSpeed = 180;     

int status = 1;
String espNowColor = ""; 

int Steps = 0;              
unsigned long lastScan = 0; 

const int checkAgain = 3000;
const int motorMoveTime  = 1000;  

uint8_t masterMac[] = {0x24, 0x6F, 0x28, 0x24, 0xE3, 0xB8}; 

typedef struct struct_message {
  char text[32];
} struct_message;
struct_message myData;

void resetOutputs() {
  digitalWrite(motor_in1, LOW);
  digitalWrite(motor_in2, LOW);
  digitalWrite(motor_in3, LOW);
  digitalWrite(motor_in4, LOW);
}

void resetActionMotors() {
  digitalWrite(actionMotor1, LOW);
  digitalWrite(actionMotor2, LOW);
  digitalWrite(actionMotor3, LOW);
  digitalWrite(actionMotor4, LOW);
}

void returnToStartByTime(int currentStep) {
  if (currentStep == 0) {
    return;
  }

  Serial.println("Returning to Start Point");
  digitalWrite(motor_in1, LOW);
  digitalWrite(motor_in2, HIGH);
  digitalWrite(motor_in3, LOW);
  digitalWrite(motor_in4, HIGH);
  
  if (currentStep == 1) {
    Serial.println("From Slot 2: Reverse 0.5 sec");
    delay(500);
  } 
  else if (currentStep == 2) {
    Serial.println("From Slot 3: Reverse 1.0 sec");
    delay(1000);
  }
  
  resetOutputs();
  delay(500); 
}

void sendBackgroundBack() {
  struct_message msg;
  strcpy(msg.text, "background");
  esp_now_send(masterMac, (uint8_t *) &msg, sizeof(msg));
  Serial.println("--> Sent 'background' back to master Mac.");
}

void OnDataRecv(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  Serial.println("OnDataRecv Called");
  memcpy(&myData, incomingData, sizeof(myData));
  espNowColor = String(myData.text);
  espNowColor.trim();
  Serial.println("ESP-NOW RECEIVE SUCCESS");
  Serial.print("Data : ");
  Serial.println(espNowColor);

  if (espNowColor == "red") {
    Serial.println("red received");
  } 
  else if (espNowColor == "yellow") {
    Serial.println("yellow received");
  } 
  else if (espNowColor == "green") {
    Serial.println("green received");
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  delay(100);
    Serial.print("My MAC: ");
Serial.println(WiFi.macAddress());
  
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_register_recv_cb(OnDataRecv);

 esp_now_peer_info_t peerInfo;
  memset(&peerInfo, 0, sizeof(peerInfo));
  
  memcpy(peerInfo.peer_addr, masterMac, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  peerInfo.ifidx = WIFI_IF_STA;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add master peer");
  } else {
    Serial.println("--> Successfully added master peer!");
  }
  
  pinMode(pin6, INPUT_PULLDOWN);
  pinMode(pin7, INPUT_PULLDOWN);

  pinMode(motor_in1, OUTPUT);
  pinMode(motor_in2, OUTPUT);
  pinMode(motor_in3, OUTPUT);
  pinMode(motor_in4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(actionMotor1, OUTPUT);
  pinMode(actionMotor2, OUTPUT);
  pinMode(actionMotor3, OUTPUT);
  pinMode(actionMotor4, OUTPUT);
  pinMode(ENA2, OUTPUT);
  pinMode(ENB2, OUTPUT);
  
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
  analogWrite(ENA2, actionMotorSpeed);
  analogWrite(ENB2, actionMotorSpeed);
  
  resetOutputs();
  resetActionMotors(); 
  
  lastScan = millis(); 
  Serial.println("Receiver Ready");
}

void loop() {

  if (status == 2) {
    if (Steps > 0) {
      returnToStartByTime(Steps);
    }
    Steps = 0;           
    status = 1; 
    espNowColor = "";
    lastScan = millis();
    return;
  }

  if (espNowColor == "background") {
    resetOutputs();    
    resetActionMotors();
    Steps = 0; 
    status = 1;
    espNowColor = "";
    delay(10);
    return; 
  }

  int s6 = digitalRead(pin6);
  int s7 = digitalRead(pin7);
  String matchedColor = "";

  if (s6 == HIGH && s7 == HIGH)      matchedColor = "red";
  else if (s6 == HIGH && s7 == LOW)  matchedColor = "yellow";
  else if (s6 == LOW && s7 == HIGH)  matchedColor = "green";

  if (espNowColor != "") {
    
    // RED MATCH
    if (matchedColor == "red" && espNowColor == "red") {
      Serial.println("RED MATCH");
      resetOutputs(); delay(500);

      digitalWrite(actionMotor3, HIGH); 
      digitalWrite(actionMotor4, LOW); 
      delay(3000);                      
      digitalWrite(actionMotor3, LOW);  
      digitalWrite(actionMotor4, LOW); 
      delay(200);

      Serial.println("Waiting 2 seconds to check background...");
      delay(2000); 
      
      if (digitalRead(pin6) == LOW && digitalRead(pin7) == LOW) {
        sendBackgroundBack();
      }

      espNowColor = "";
      if (Steps == 0) { status = 1; lastScan = millis(); } 
      else { status = 2; }
    }
     
    // YELLOW MATCH
    else if (matchedColor == "yellow" && espNowColor == "yellow") {
      Serial.println("YELLOW MATCH");
      resetOutputs(); delay(500);

      digitalWrite(actionMotor3, HIGH); 
      digitalWrite(actionMotor4, LOW); 
      delay(3000);                      
      digitalWrite(actionMotor3, LOW);  
      digitalWrite(actionMotor4, LOW); 
      delay(200);
      
      Serial.println("Waiting 2 seconds to check background...");
      delay(2000); 
      
      if (digitalRead(pin6) == LOW && digitalRead(pin7) == LOW) {
        sendBackgroundBack();
      }

      espNowColor = "";
      if (Steps == 0) { status = 1; lastScan = millis(); } 
      else { status = 2; }
    }
    
    // GREEN MATCH
    else if (matchedColor == "green" && espNowColor == "green") {
      Serial.println("GREEN MATCH");
      resetOutputs(); delay(500);

      digitalWrite(actionMotor3, HIGH); 
      digitalWrite(actionMotor4, LOW); 
      delay(3000);                      
      digitalWrite(actionMotor3, LOW);  
      digitalWrite(actionMotor4, LOW); 
      delay(200);
      
      Serial.println("Waiting 2 seconds to check background...");
      delay(2000); 
      
      if (digitalRead(pin6) == LOW && digitalRead(pin7) == LOW) {
        sendBackgroundBack();
      }

      espNowColor = "";
      if (Steps == 0) { status = 1; lastScan = millis(); } 
      else { status = 2; }
    }

    else {
      if (millis() - lastScan >= checkAgain) {
        if (Steps < 2) {
          Serial.print("Moving to next Step: "); Serial.println(Steps + 1);
          
          digitalWrite(motor_in1, HIGH);  digitalWrite(motor_in2, LOW);
          digitalWrite(motor_in3, HIGH);  digitalWrite(motor_in4, LOW);
          delay(motorMoveTime); 
          resetOutputs();       
          
          Steps++;            
          lastScan = millis();
        } 
        else {
          returnToStartByTime(Steps);
          Steps = 0;           
          lastScan = millis(); 
          sendBackgroundBack(); 
        }
      }
    }
  } 
  else {
    resetOutputs();
    lastScan = millis();
  }

  delay(10);
}