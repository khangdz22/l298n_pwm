// Khai báo chân đi?u khi?n Đ?ng cơ A
const int enA = 5; // PWM t?c đ?
const int in1 = 4;
const int in2 = 3;

// Khai báo chân đi?u khi?n Đ?ng cơ B
const int enB = 6; // PWM t?c đ?
const int in3 = 7;
const int in4 = 8;

int pwmVal = 0; // Bi?n lưu giá tr? băm xung PWM

void setup() {
  Serial.begin(9600); // Kh?i t?o Serial truy?n d? li?u lên Serial Plotter

  pinMode(enA, OUTPUT); pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(enB, OUTPUT); pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);

  // Tr?ng thái ban đ?u: D?ng đ?ng cơ
  stopCar();
}

void loop() {
  // 1. Ch?y Ti?n và băm xung tăng / gi?m t?c đ?
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);

  // Tăng t?c đ? t? 0 -> 255
  for (pwmVal = 0; pwmVal <= 255; pwmVal += 5) {
    analogWrite(enA, pwmVal);
    analogWrite(enB, pwmVal);
    
    // In giá tr? lên Serial theo đ?nh d?ng cho Serial Plotter
    Serial.print("PWM_Value:");
    Serial.println(pwmVal);
    delay(30);
  }

  // Gi?m t?c đ? t? 255 -> 0
  for (pwmVal = 255; pwmVal >= 0; pwmVal -= 5) {
    analogWrite(enA, pwmVal);
    analogWrite(enB, pwmVal);
    
    Serial.print("PWM_Value:");
    Serial.println(pwmVal);
    delay(30);
  }

  stopCar();
  delay(1000);

  // 2. Ch?y Lùi và băm xung tăng / gi?m t?c đ?
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);

  for (pwmVal = 0; pwmVal <= 255; pwmVal += 5) {
    analogWrite(enA, pwmVal);
    analogWrite(enB, pwmVal);
    
    Serial.print("PWM_Value:");
    Serial.println(pwmVal);
    delay(30);
  }

  stopCar();
  delay(1000);
}

void stopCar() {
  analogWrite(enA, 0);
  analogWrite(enB, 0);
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}