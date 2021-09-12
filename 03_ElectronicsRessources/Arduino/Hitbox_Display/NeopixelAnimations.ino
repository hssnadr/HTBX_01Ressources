void background(int c_) {
  // Set all pixels the same color
  for (int i = 0; i < nPix; i++) {
    setPixColor(i, c_);
  }
}

//-----------------------------------------------------
//------------------ ANIMATIONS -----------------------
//-----------------------------------------------------
void saveScreenAnimation(int col_) {
  background(BLACK0);
  int dStroke_ = 50;
  float angle_ = PI * cos(millis() / 250.);

  float speed_ = cos(millis() / 200.);
//  drawFillCircle((speed_*0.5 + 1) * widthPannel / 2., (speed_*0.5 + 1) * heightPannel / 2., abs(speed_) * widthPannel / 6., col_);
//  drawFillCircle((speed_*0.5 + 1) * widthPannel / 2., (speed_*0.5 + 1) * heightPannel / 2., abs(speed_) * widthPannel / 6. - 60, black);

//  drawSplitScreen(angle_, widthPannel/2., heightPannel/2., col_);
//  drawFillCircle((speed_*0.5 + 1) * widthPannel / 2., (speed_*0.5 + 1) * heightPannel / 2., abs(speed_) * widthPannel / 6. - 60, black);

//   drawThickLine(speed_ * PI/4., widthPannel*3./4., heightPannel/4., 20, col_);
//   drawThinLine(PI/4., speed_ * widthPannel/2., heightPannel/2., col_);

   plasma();
//   drawRectangle(0, heightPannel*3/4., widthPannel, heightPannel*3/4., 0, black);

   /*
   // Hitbox screensaver
   drawThickLine(0, widthPannel / 2., (cos(millis() / 666.) + 1) * heightPannel / 2., 10, col_);
   drawThickLine(0, widthPannel / 2., (cos(millis() / 444.) + 1) * heightPannel / 2., 10, col_);
   drawThickLine(PI / 2, (cos(millis() / 666.) + 1) * widthPannel / 2., heightPannel / 2., 20, col_);
   drawThickLine(PI / 2, (cos(millis() / 555.) + 1) * widthPannel / 2., heightPannel / 2., 20, col_);
   */

   /*
   drawFillCircle(widthPannel / 2., heightPannel*3/4., 300, white);
   drawFillCircle(widthPannel / 2., heightPannel*3/4., 280, black);
   */

   
   /*
   // ---------------  CROSS
   int crossThick_ = 300*abs(speed_) + 100;
   // int crossThick_ = 200;

   // Mask
   drawRectangle(widthPannel/2, 0, crossThick_, heightPannel, crossThick_/2., 0, 0, black);
   drawRectangle(0, heightPannel*3/4., widthPannel, crossThick_, 0, crossThick_/2., 0, black);

   // Line left
   drawThinSegment(widthPannel/2 - crossThick_/2., heightPannel*3/4. + crossThick_/2., PI/2., heightPannel*3/4., white);
   drawThinSegment(widthPannel/2 - crossThick_/2., heightPannel*3/4. - crossThick_/2., -PI/2., heightPannel, white);
   drawThinSegment(widthPannel/2 - crossThick_/2., heightPannel*3/4. + crossThick_/2., PI, widthPannel/2 - crossThick_/2., white);
   drawThinSegment(widthPannel/2 - crossThick_/2., heightPannel*3/4. - crossThick_/2., PI, widthPannel/2 - crossThick_/2., white);

   // Line right
   drawThinSegment(widthPannel/2 + crossThick_/2., heightPannel*3/4. + crossThick_/2., PI/2., heightPannel*3/4., white);
   drawThinSegment(widthPannel/2 + crossThick_/2., heightPannel*3/4. - crossThick_/2., -PI/2., heightPannel, white);
   drawThinSegment(widthPannel/2 + crossThick_/2., heightPannel*3/4. + crossThick_/2., 0, widthPannel/2 - crossThick_/2., white);
   drawThinSegment(widthPannel/2 + crossThick_/2., heightPannel*3/4. - crossThick_/2., 0, widthPannel/2 - crossThick_/2., white);
   // ---------------  
  */

   /*
   // Rectangle
   drawRectangle(widthPannel/2. - 200, heightPannel/2. - 300, 400, 200, angle_, col_);

   // Segment offset
   drawThinSegment(widthPannel/2., heightPannel/2., angle_, 400, 200, col_);
   drawThinSegment(widthPannel/2., heightPannel/2., angle_ + PI/2., 400, 200, col_);

   // Rectangle offset
   drawRectangle(widthPannel/2. - 200, heightPannel/2. - 300, 400, 200, 200, 100, -angle_, white);
   drawRectangle(widthPannel/2. - 200, heightPannel/2. - 300, 350, 150, 350/2., 150/2., -angle_, black);
   */
}

void endGameAnimation(int col_) {
  background(BLACK0);
  float coef_ = (millis() - timerEndGame0) / ((float)timeEndGame);
  coef_ = map(coef_, 0, 1, -0.1, 1.1);
  
  // Horizontal lines going up
  drawThickLine(0, widthPannel / 2., coef_ * heightPannel          , 10,   col_);
  drawThickLine(0, widthPannel / 2., coef_ * heightPannel - 2 * dhY  , 10, col_);
  drawThickLine(0, widthPannel / 2., coef_ * heightPannel - 4 * dhY  , 10, col_);

  // Horizontal lines going down
  drawThickLine(0, widthPannel / 2., heightPannel * (1 - coef_)          , 10, col_);
  drawThickLine(0, widthPannel / 2., heightPannel * (1 - coef_) + 2 * dhY  , 10, col_);
  drawThickLine(0, widthPannel / 2., heightPannel * (1 - coef_) + 4 * dhY  , 10, col_);
}

void hitDisplay(int col_) {
  if (millis() - timerHit0 < timeHitDisplay) {
    for (int i = COLS / 2 - 6; i < COLS / 2 + 6; i++) {
      int pix_ = getPixIndex(i, 1);
      setPixColor(pix_, col_);
    }
    for (int i = COLS / 2 - 6 ; i < COLS / 2 + 6 ; i++) {
      int pix_ = getPixIndex(i, ROWS - 2);
      setPixColor(pix_, col_);
    }
  }
  else {
    if (isHit) {
      // turn off hit display only once after hit is over
      for (int i = COLS / 2 - 6; i < COLS / 2 + 6; i++) {
        int pix_ = getPixIndex(i, 1); // sedonc led strip
        setPixColor(pix_, BLACK0);
      }
      for (int i = COLS / 2 - 6; i < COLS / 2 + 6; i++) {
        int pix_ = getPixIndex(i, ROWS - 2);
        setPixColor(pix_, BLACK0);
      }
      isHit = false ;
    }
  }
}

void grid(int c_) {
  background(BLACK0);
  drawThickLine(PI / 2, (cos(millis() / 666.) + 1) * widthPannel / 2., heightPannel / 2., 20, c_);
  drawThickLine(PI / 2, (cos(millis() / 555.) + 1) * widthPannel / 2., heightPannel / 2., 20, c_);

  for (int i = 0; i <= widthPannel; i += dwX) {
    for (int j = 0; j <= heightPannel; j += 2 * dhY) {
      setPixColorXY(i, j, c_);
    }
  }
}
