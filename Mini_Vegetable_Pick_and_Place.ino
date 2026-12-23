#include <Servo.h>
#include <SoftwareSerial.h>

// Bluetooth RX, TX
SoftwareSerial BT(2, 3);

// Servo objects
Servo servo1;
Servo servo2;

String input = "";

void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  servo1.attach(9);
  servo2.attach(10);

  servo1.write(90);
  servo2.write(90);

  BT.println("Two Servo Controller Ready");
}

void loop() {
  while (BT.available()) {
    char c = BT.read();

    if (c == '\n' || c == '\r') {
      processCommand(input);
      input = "";
    }
    else if (input.length() < 20) {
      input += c;
    }
  }
}

void processCommand(String cmd) {
  cmd.trim();

  int comma = cmd.indexOf(',');

  if (comma < 0) return;

  String motor = cmd.substring(0, comma);
  int angle = cmd.substring(comma + 1).toInt();

  angle = constrain(angle, 0, 180);

  if (motor == "S1") {
    servo1.write(angle);
  }
  else if (motor == "S2") {
    servo2.write(angle);
  }

  Serial.println(cmd);
}
