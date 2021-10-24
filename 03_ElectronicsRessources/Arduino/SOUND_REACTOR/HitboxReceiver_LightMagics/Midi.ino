//----------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------
//-------------                                                                                      -------------
//                                                    MIDI IN
//-------------                                                                                      -------------
//----------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------

void myNoteOn(byte channel_, byte note_, byte velocity_) {
  // When using MIDIx4 or MIDIx16, usbMIDI.getCable() can be used
  // to read which of the virtual MIDI cables received this message.
  Serial.print("Note On, ch=");
  Serial.print(channel_, DEC);
  Serial.print(", note=");
  Serial.print(note_, DEC);
  Serial.print(", velocity_=");
  Serial.println(velocity_, DEC);

  // channel = channel_;
  // note = note_;
  // velocity = velocity_;
  // isNote = true;
  mainSetNote(channel_, note_, velocity_);
}

void myNoteOff(byte channel_, byte note_, byte velocity_) {
  Serial.print("Note Off, ch=");
  Serial.print(channel_, DEC);
  Serial.print(", note=");
  Serial.print(note_, DEC);
  Serial.print(", velocity_=");
  Serial.println(velocity_, DEC);

  mainStopNote(channel_, note_);
}

void myControlChange(byte channel_, byte control, byte value) {
  Serial.print("Control Change, ch=");
  Serial.print(channel_, DEC);
  Serial.print(", control=");
  Serial.print(control, DEC);
  Serial.print(", value=");
  Serial.println(value, DEC);
}

byte clockCounter = 0;
void myClock() {
  // Update clock counter
  clockCounter++;
  if (clockCounter == 24) {
    pushTapTracking("synched");
    clockCounter = 0;
  }
}

void myStart() {
  Serial.println("Start");
}

void myContinue() {
  Serial.println("Continue");
}

void myStop() {
  Serial.println("Stop");
}