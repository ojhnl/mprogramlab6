// 4-разрядный семисегментный индикатор (прямое подключение)
// Сегменты: a=12, b=10, c=6, d=8, e=9, f=11, g=5, dp=7
// Разряды: 1=13, 2=3, 3=2, 4=4

const byte digitPins[] = {4, 2, 3, 13};
const byte segmentPins[] = {12, 10, 6, 8, 9, 11, 5, 7};

  const byte numTable[] = {
    0b00111111, // 0
    0b00000110, // 1
    0b01011011, // 2
    0b01001111, // 3
    0b01100110, // 4
    0b01101101, // 5
    0b01111101, // 6
    0b00000111, // 7
    0b01111111, // 8
    0b01101111  // 9
};

int displayValue = 0;
byte currentDigit = 0;

void setup() {
  Serial.begin(9600);
  for (byte i = 0; i < 4; i++) {
    pinMode(digitPins[i], OUTPUT);
    digitalWrite(digitPins[i], HIGH);
  }
  for (byte i = 0; i < 8; i++) {
    pinMode(segmentPins[i], OUTPUT);
    digitalWrite(segmentPins[i], HIGH);
  }
  Serial.println("Enter a number 0..9999");
}

void loop() {
  scanDisplay();

  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() == 0) return;

    bool isNumber = true;
    for (byte i = 0; i < input.length(); i++) {
      if (!isDigit(input[i])) { isNumber = false; break; }
    }

    if (isNumber) {
      long num = input.toInt();
      if (num > 9999) num = 9999;
      if (num < 0) num = 0;
      displayValue = (int)num;
      Serial.print("Displaying: ");
      Serial.println(displayValue);
    } else {
      Serial.println("Error: enter a number 0..9999");
    }
  }
}

void scanDisplay() {
  for (byte i = 0; i < 4; i++) digitalWrite(digitPins[i], LOW);

  int divisor = 1;
  for (byte i = 0; i < (3 - currentDigit); i++) divisor *= 10;
  byte digitValue = (displayValue / divisor) % 10;

  byte pattern = numTable[digitValue];
  for (byte s = 0; s < 8; s++) {
    digitalWrite(segmentPins[s], (pattern >> s) & 1);
  }

  digitalWrite(digitPins[currentDigit], HIGH);
  currentDigit++;
  if (currentDigit >= 4) currentDigit = 0;
  delay(2);
}