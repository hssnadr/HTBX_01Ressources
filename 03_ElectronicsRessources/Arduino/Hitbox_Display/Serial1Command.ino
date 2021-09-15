void setImpact(char command_[20]) {
  // Get x coordinate
  String msg_ = command_[1];
  msg_ += command_[2];
  msg_ += command_[3];
  float ix_ = hexToDec(msg_) / (float)hexToDec("FFF");

  // Get Y coordinate
  msg_ = command_[5];
  msg_ += command_[6];
  msg_ += command_[7];
  float iy_ = hexToDec(msg_) / (float)hexToDec("FFF");

  Serial.print("IMPACT \t");
  Serial.print(ix_);
  Serial.print("\t");
  Serial.print(iy_);

  int mmX_ = dwX * COLS * ix_; // coordinate X in millimetre
  int mmY_ = dhY * ROWS * iy_;

  Serial.print("\t");
  Serial.print(mmX_);
  Serial.print("\t");
  Serial.print(mmY_);
  Serial.println();

  // drawFillCircle(int cx_, int cy_, int r_,  int c_ );
}
