const byte numChars = 20;
char rx1Chars[numChars];
char tempChars[numChars];        // temporary array for use when parsing
static byte charIndx = 0;
boolean newData = false;
char startMarker = '<';
char endMarker = '>';

void setupSerial1() {
  Serial1.begin(1000000);
  Serial.println("Start Receive");
  if (Serial1.available() > 0) {
    Serial1.clear();
    delay(50);
  }
}

void loopSerial1() {
  getRX1message();

  if (newData == true) {
    strcpy(tempChars, rx1Chars);

    // Print received message
    String msg_ = "";
    for (int i = 0; i < charIndx; i++) {
      msg_ += (char)tempChars[i];
    }
    Serial.println(msg_);

    // Trig command
    if (charIndx == 8) {
      switch (tempChars[0]) {
        case 'I':
          Serial.println("Serial 1 -> case I");
          setImpact(tempChars);
          break;
        default:
          Serial.println("default SERIAL 1");
      }
    }

    charIndx = 0;

    newData = false;
  }
}

void getRX1message() {
  static boolean recvInProgress_ = false;
  char rc_;

  while (Serial1.available() > 0 && newData == false) {
    rc_ = Serial1.read();

    if (recvInProgress_ == true) {
      if (rc_ != endMarker) {
        rx1Chars[charIndx] = rc_;
        charIndx++;
        if (charIndx >= numChars) {
          charIndx = numChars - 1;
        }
      }
      else {
        rx1Chars[charIndx] = '\0'; // terminate the string
        recvInProgress_ = false;
        newData = true;
      }
    }
    else if (rc_ == startMarker) {
      charIndx = 0;
      recvInProgress_ = true;
    }
    else {
      Serial.print("Unexpected character: ");
      Serial.println(rc_);
    }
  }
}
