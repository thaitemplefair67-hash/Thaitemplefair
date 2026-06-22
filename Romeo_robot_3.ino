#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// สร้าง Object สำหรับโมดูล PCA9685
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

// --- ปรับค่าพัลส์
#define SERVO_360_CW       92 
#define SERVO_360_CCW      88
#define SERVO_360_STOP     90    

#define SERVO_180_0_DEG    150   
#define SERVO_180_90_DEG   375

// กำหนดช่องแชนแนลบนบอร์ด PCA9685
const int servo_1 = 0; // MG996R (360)
const int servo_2 = 1; // MG996R (360)
const int servo_3 = 2; // MG996R (360)
const int servo_4 = 3; // MG996R (360)
const int servo_5 = 4; // MG995  (180)
const int servo_6 = 5; // MG995  (180)
const int servo_7 = 6; // MG996R (360)
const int servo_8 = 7; // MG996R (360)
const int servo_9 = 8;

// ตั้งค่า ESP-NOW
uint8_t broadcastAddress[] = {0x3C, 0x71, 0xBF, 0xF1, 0x3C, 0x84}; 
typedef struct struct_message {
  char text[32];
} struct_message;
struct_message myData;
esp_now_peer_info_t peerInfo;

const int pin_PH13 = 25; 
const int pin_PH14 = 26;
const int pin_PH3 = 33;

const int motor_IN1 = 16;  
const int motor_IN2 = 17;  
const int motor_IN3 = 23; 
const int motor_IN4 = 18; 
const int ENA = 4;
const int ENB = 19;

const int motor2_IN1 = 32;   
const int motor2_IN2 = 14;  
const int motor2_IN3 = 27; 
const int motor2_IN4 = 5; 
const int ENA2 = 13;   
const int ENB2 = 15;   

const int motorSpeed = 120; 
String lastAction = "";
bool isSendSuccess = false;

// ฟังก์ชันจำลองการเคลื่อนที่ช้าๆ สำหรับเซอร์โว 180 องศา (MG995)
void moveServo180Slow(int channel, int startPulse, int endPulse) {
  if (startPulse < endPulse) {
    for (int pulse = startPulse; pulse <= endPulse; pulse += 2) {
      pwm.setPWM(channel, 0, pulse);
      delay(15);
    }
  } else {
    for (int pulse = startPulse; pulse >= endPulse; pulse -= 2) {
      pwm.setPWM(channel, 0, pulse);
      delay(15);
    }
  }
}

void sendEspNow(const char* message) {
  Serial.print("Sending : ");
  Serial.println(message);
  strcpy(myData.text, message);
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
  if (result == ESP_OK) {
    Serial.print("Sent success: ");
    Serial.println(message);
  } else {
    Serial.println("Sent failed");
  }
}

void stopMotors() {
  analogWrite(ENA, 0);  analogWrite(ENB, 0);
  analogWrite(ENA2, 0); analogWrite(ENB2, 0);
  
  digitalWrite(motor_IN1, LOW); digitalWrite(motor_IN2, LOW);
  digitalWrite(motor_IN3, LOW); digitalWrite(motor_IN4, LOW);
  
  digitalWrite(motor2_IN1, LOW); digitalWrite(motor2_IN2, LOW);
  digitalWrite(motor2_IN3, LOW); digitalWrite(motor2_IN4, LOW);
}

void resetAllServos() {
  pwm.setPWM(servo_1, 0, SERVO_360_STOP); delay(10);
  pwm.setPWM(servo_2, 0, SERVO_360_STOP); delay(10);
  pwm.setPWM(servo_3, 0, SERVO_360_STOP); delay(10);
  pwm.setPWM(servo_4, 0, SERVO_360_STOP); delay(10);
  pwm.setPWM(servo_5, 0, SERVO_180_0_DEG); delay(10); 
  pwm.setPWM(servo_6, 0, SERVO_180_0_DEG); delay(10); 
  pwm.setPWM(servo_7, 0, SERVO_360_STOP); delay(10);
  pwm.setPWM(servo_8, 0, SERVO_360_STOP); delay(10);
  pwm.setPWM(servo_9, 0, SERVO_360_STOP); delay(10);
}

void actionDartThrow() {
  Serial.println("DART THROW START (SLOW MODE)");

  stopMotors();
  delay(1000);

  // ทำท่าปา
  analogWrite(ENA, motorSpeed);   analogWrite(ENB, motorSpeed);
  analogWrite(ENA2, motorSpeed);  analogWrite(ENB2, motorSpeed);
  digitalWrite(motor_IN1, LOW);   digitalWrite(motor_IN2, HIGH);
  digitalWrite(motor_IN3, HIGH);  digitalWrite(motor_IN4, LOW);
  digitalWrite(motor2_IN1, LOW);  digitalWrite(motor2_IN2, HIGH);
  digitalWrite(motor2_IN3, HIGH); digitalWrite(motor2_IN4, LOW);
  delay(600);
  stopMotors();
  delay(3000); // ดีเลย์ 3 วินาที

  // 1. เซอร์โวตัวที่ 1 (MG996R) หมุนตามเข็มช้าๆ 2 วินาที
  Serial.println("Servo 1: Ultra Slow CW (2s)");
  pwm.setPWM(servo_1, 0, SERVO_360_CW);
  delay(2000);
  pwm.setPWM(servo_1, 0, SERVO_360_STOP);
  delay(3000); // ดีเลย์ 3 วินาที

  // 2. เซอร์โวตัวที่ 2 (MG996R) หมุนตามเข็มช้าๆ 1 วินาที
  Serial.println("Servo 2: Ultra Slow CW (1s)");
  pwm.setPWM(servo_2, 0, SERVO_360_CW);
  delay(1000);
  pwm.setPWM(servo_2, 0, SERVO_360_STOP);
  delay(3000); // ดีเลย์ 3 วินาที

  // 3. เซอร์โวตัวที่ 3 (MG996R) หมุนตามเข็มช้าๆ 1 วินาที
  Serial.println("Servo 3: Ultra Slow CW (1s)");
  pwm.setPWM(servo_3, 0, SERVO_360_CW);
  delay(1000);
  pwm.setPWM(servo_3, 0, SERVO_360_STOP);
  delay(3000); // ดีเลย์ 3 วินาที

  // 4. เซอร์โวตัวที่ 4 (MG996R) หมุนตามเข็มช้าๆ 1 วินาที
  Serial.println("Servo 4: Ultra Slow CW (1s)");
  pwm.setPWM(servo_4, 0, SERVO_360_CW);
  delay(1000);
  pwm.setPWM(servo_4, 0, SERVO_360_STOP);
  delay(3000); // ดีเลย์ 3 วินาที

  // 5. เซอร์โวตัวที่ 5 (MG995) ค่อยๆ กวาดมุมไปที่ 90 องศาแบบช้าๆ
  Serial.println("Servo 5: Sweeping slowly to 90 Deg");
  moveServo180Slow(servo_5, SERVO_180_0_DEG, SERVO_180_90_DEG);
  delay(3000); // ค้างไว้ 3 วินาที
  
  // จากนั้น เซอร์โวตัวที่ 5 ค่อยๆ กวาดมุมกลับไปที่ 0 องศาแบบช้าๆ
  Serial.println("Servo 5: Sweeping slowly to 0 Deg");
  moveServo180Slow(servo_5, SERVO_180_90_DEG, SERVO_180_0_DEG);
  delay(3000); // ดีเลย์ 3 วินาที

  // 6. เซอร์โวตัวที่ 4 (MG996R) หมุนทวนเข็มช้าๆ 1 วินาที
  Serial.println("Servo 4: Ultra Slow CCW (1s)");
  pwm.setPWM(servo_4, 0, SERVO_360_CCW);
  delay(1000);
  pwm.setPWM(servo_4, 0, SERVO_360_STOP);
  delay(3000); // ดีเลย์ 3 วินาที

  // 7. เซอร์โวตัวที่ 3 (MG996R) หมุนทวนเข็มช้าๆ 1 วินาที
  Serial.println("Servo 3: Ultra Slow CCW (1s)");
  pwm.setPWM(servo_3, 0, SERVO_360_CCW);
  delay(1000);
  pwm.setPWM(servo_3, 0, SERVO_360_STOP);
  delay(3000); // ดีเลย์ 3 วินาที

  // 8. เซอร์โวตัวที่ 2 (MG996R) หมุนทวนเข็มช้าๆ 1 วินาที
  Serial.println("Servo 2: Ultra Slow CCW (1s)");
  pwm.setPWM(servo_2, 0, SERVO_360_CCW);
  delay(1000);
  pwm.setPWM(servo_2, 0, SERVO_360_STOP);
  delay(3000); // ดีเลย์ 3 วินาที

  // 9. เซอร์โวตัวที่ 1 (MG996R) หมุนทวนเข็มช้าๆ 2 วินาที
  Serial.println("Servo 1: Ultra Slow CCW (2s)");
  pwm.setPWM(servo_1, 0, SERVO_360_CCW);
  delay(2000);
  pwm.setPWM(servo_1, 0, SERVO_360_STOP);
  delay(3000); // ดีเลย์ 3 วินาที

  // 10. เซอร์โวตัวที่ 6 (MG995) ค่อยๆ กวาดมุมไปที่ 90 องศาแบบช้าๆ
  Serial.println("Servo 6: Sweeping slowly to 90 Deg");
  moveServo180Slow(servo_6, SERVO_180_0_DEG, SERVO_180_90_DEG);
  delay(3000); // ค้างไว้ 3 วินาที
  
  // จากนั้น ค่อยๆ กวาดมุมกลับมาที่ 0
  Serial.println("Servo 6: Sweeping slowly to 0 Deg");
  moveServo180Slow(servo_6, SERVO_180_90_DEG, SERVO_180_0_DEG);
  delay(3000); // ดีเลย์ 3 วินาที

  // 11. เซอร์โวตัวที่ 7 (MG996R) ตามเข็มช้าๆ 1 วิ -> ดีเลย์ 3 วิ -> ทวนเข็มช้าๆ 1 วิ
  Serial.println("Servo 7: Slow CW then CCW");
  pwm.setPWM(servo_7, 0, SERVO_360_CW);   delay(1000);
  pwm.setPWM(servo_7, 0, SERVO_360_STOP); delay(3000); 
  pwm.setPWM(servo_7, 0, SERVO_360_CCW);  delay(1000);
  pwm.setPWM(servo_7, 0, SERVO_360_STOP); delay(3000); 

  // 12. เซอร์โวตัวที่ 8 (MG996R) ตามเข็มช้าๆ 1 วิ -> ดีเลย์ 3 วิ -> ทวนเข็มช้าๆ 1 วิ
  Serial.println("Servo 8: Slow CW then CCW");
  pwm.setPWM(servo_8, 0, SERVO_360_CW);   delay(1000);
  pwm.setPWM(servo_8, 0, SERVO_360_STOP); delay(3000); 
  pwm.setPWM(servo_8, 0, SERVO_360_CCW);  delay(1000);
  pwm.setPWM(servo_8, 0, SERVO_360_STOP); delay(3000); 

  // 13. เซอร์โวตัวที่ 9 (MG996R) ตามเข็มช้าๆ 1 วิ -> ดีเลย์ 3 วิ -> ทวนเข็มช้าๆ 1 วิ
  Serial.println("Servo 9: Slow CW then CCW");
  pwm.setPWM(servo_9, 0, SERVO_360_CW);   delay(1000);
  pwm.setPWM(servo_9, 0, SERVO_360_STOP); delay(3000); 
  pwm.setPWM(servo_9, 0, SERVO_360_CCW);  delay(1000);
  pwm.setPWM(servo_9, 0, SERVO_360_STOP); delay(3000); 

  // ทำท่าปา
  analogWrite(ENA, motorSpeed);   analogWrite(ENB, motorSpeed);
  analogWrite(ENA2, motorSpeed);  analogWrite(ENB2, motorSpeed);
  digitalWrite(motor_IN1, HIGH);  digitalWrite(motor_IN2, LOW);
  digitalWrite(motor_IN3, LOW);   digitalWrite(motor_IN4, HIGH);
  digitalWrite(motor2_IN1, HIGH); digitalWrite(motor2_IN2, LOW);
  digitalWrite(motor2_IN3, LOW);  digitalWrite(motor2_IN4, HIGH);
  delay(600);

  stopMotors();
  Serial.println("DART THROW FINISH");
}

void moveForward(int speed) {
  analogWrite(ENA, speed); analogWrite(ENB, speed);
  analogWrite(ENA2, speed); analogWrite(ENB2, speed);
  digitalWrite(motor_IN1, HIGH); digitalWrite(motor_IN2, LOW);
  digitalWrite(motor_IN3, HIGH);  digitalWrite(motor_IN4, LOW);
  digitalWrite(motor2_IN1, HIGH); digitalWrite(motor2_IN2, LOW);
  digitalWrite(motor2_IN3, HIGH);  digitalWrite(motor2_IN4, LOW);
}

void turnRight(int speed) {
  analogWrite(ENA, speed);  analogWrite(ENB, speed);
  analogWrite(ENA2, speed); analogWrite(ENB2, speed);
  digitalWrite(motor_IN1, HIGH);  digitalWrite(motor_IN2, LOW);
  digitalWrite(motor_IN3, HIGH); digitalWrite(motor_IN4, LOW);
  digitalWrite(motor2_IN1, LOW); digitalWrite(motor2_IN2, HIGH);
  digitalWrite(motor2_IN3, LOW);  digitalWrite(motor2_IN4, HIGH);
}

void turnLeft(int speed) {
  analogWrite(ENA, speed);  analogWrite(ENB, speed);
  analogWrite(ENA2, speed); analogWrite(ENB2, speed);
  digitalWrite(motor_IN1, LOW); digitalWrite(motor_IN2, HIGH);
  digitalWrite(motor_IN3, LOW);  digitalWrite(motor_IN4, HIGH);
  digitalWrite(motor2_IN1, HIGH);  digitalWrite(motor2_IN2, LOW);
  digitalWrite(motor2_IN3, HIGH); digitalWrite(motor2_IN4, LOW);
}

void OnDataRecv(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  struct_message recvData;
  memcpy(&recvData, incomingData, sizeof(recvData));
  String text = String(recvData.text);
  text.trim();

  Serial.print("Received from Receiver: ");
  Serial.println(text);

  if (text == "background") {
    resetAllServos(); 
    lastAction = "background"; 
  }
}

void OnDataSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  if (status == ESP_NOW_SEND_SUCCESS) {
    Serial.println("Send Success");
    isSendSuccess = true;
  } else {
    Serial.println("Send Fail");
    isSendSuccess = false;
  }
}

void setup() {
  Serial.begin(115200);

  digitalWrite(motor_IN1, LOW);  digitalWrite(motor_IN2, LOW);
  digitalWrite(motor_IN3, LOW);  digitalWrite(motor_IN4, LOW);
  digitalWrite(ENA, LOW);        digitalWrite(ENB, LOW);

  digitalWrite(motor2_IN1, LOW); digitalWrite(motor2_IN2, LOW);
  digitalWrite(motor2_IN3, LOW); digitalWrite(motor2_IN4, LOW);
  digitalWrite(ENA2, LOW);       digitalWrite(ENB2, LOW);

  pinMode(motor_IN1, OUTPUT); pinMode(motor_IN2, OUTPUT);
  pinMode(motor_IN3, OUTPUT); pinMode(motor_IN4, OUTPUT);
  pinMode(ENA, OUTPUT);       pinMode(ENB, OUTPUT);

  pinMode(motor2_IN1, OUTPUT); pinMode(motor2_IN2, OUTPUT);
  pinMode(motor2_IN3, OUTPUT); pinMode(motor2_IN4, OUTPUT);
  pinMode(ENA2, OUTPUT);       pinMode(ENB2, OUTPUT);

  stopMotors();

  Wire.begin(21, 22);
  pwm.begin();
  pwm.setOscillatorFrequency(27000000); 
  pwm.setPWMFreq(50); 
  delay(20);

  pinMode(pin_PH13, INPUT_PULLDOWN);
  pinMode(pin_PH14, INPUT_PULLDOWN);
  pinMode(pin_PH3, INPUT_PULLDOWN);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  stopMotors(); 

  esp_now_register_send_cb(OnDataSent);
  esp_now_register_recv_cb(OnDataRecv);
  
  memset(&peerInfo, 0, sizeof(peerInfo));
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;  
  peerInfo.ifidx = WIFI_IF_STA;
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
  stopMotors();
}

void loop() {
  bool r13 = digitalRead(pin_PH13);
  bool r14 = digitalRead(pin_PH14);
  bool r3  = digitalRead(pin_PH3);

  String action1 = "background";
  if      (r13 == HIGH && r14 == HIGH && r3 == LOW)  action1 = "red";
  else if (r13 == LOW  && r14 == HIGH && r3 == HIGH) action1 = "yellow";
  else if (r13 == LOW  && r14 == HIGH && r3 == LOW)  action1 = "green";
  else if (r13 == HIGH && r14 == LOW  && r3 == LOW)  action1 = "dango";
  else if (r13 == LOW  && r14 == LOW  && r3 == HIGH) action1 = "itim";
  else if (r13 == HIGH && r14 == LOW  && r3 == HIGH) action1 = "tanghulu";
  else action1 = "background";
 
  delay(25); 

  bool s_PH13 = digitalRead(pin_PH13);
  bool s_PH14 = digitalRead(pin_PH14);
  bool s_PH3  = digitalRead(pin_PH3);

  String action2 = "background";
  if      (s_PH13 == HIGH && s_PH14 == HIGH && s_PH3 == LOW)  action2 = "red";
  else if (s_PH13 == LOW  && s_PH14 == HIGH && s_PH3 == HIGH) action2 = "yellow";
  else if (s_PH13 == LOW  && s_PH14 == HIGH && s_PH3 == LOW)  action2 = "green";
  else if (s_PH13 == HIGH && s_PH14 == LOW  && s_PH3 == LOW)  action2 = "dango";
  else if (s_PH13 == LOW  && s_PH14 == LOW  && s_PH3 == HIGH) action2 = "itim";
  else if (s_PH13 == HIGH && s_PH14 == LOW  && s_PH3 == HIGH) action2 = "tanghulu";
  else action2 = "background";

  String currentAction = "background"; 
  if (action1 == action2) {
    currentAction = action1;
  }

  Serial.print("Here Pins -> PH13:"); Serial.print(s_PH13);
  Serial.print(" PH14:"); Serial.print(s_PH14);
  Serial.print(" PH3:"); Serial.print(s_PH3);
  Serial.print(" | Current Action: "); Serial.println(currentAction);

 if (currentAction != lastAction) {
    if (currentAction == "red" || currentAction == "yellow" || currentAction == "green") { 
      isSendSuccess = false; 
 
      int attempts = 0;
      while (!isSendSuccess && attempts < 3) {
        sendEspNow(currentAction.c_str());    
        delay(150); 
        attempts++;
      }
      
      if (isSendSuccess) {
        actionDartThrow(); 
      } else {
        Serial.println("--> [ERROR] Skip execution because target acknowledgement failed.");
        stopMotors();
      }
    } 
    else if (currentAction == "background") {
      Serial.println("Switching state to background");
      resetAllServos();
      stopMotors();
    }

    lastAction = currentAction; 
  }

  if      (currentAction == "dango")    { moveForward(motorSpeed); }
  else if (currentAction == "itim")     { turnRight(motorSpeed); }
  else if (currentAction == "tanghulu") { turnLeft(motorSpeed); }
  else if (currentAction == "background") {
    stopMotors(); 
  }

  delay(10); 
}