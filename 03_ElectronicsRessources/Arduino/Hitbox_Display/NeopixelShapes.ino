//-----------------------------------------------------
//---------------- GEOMETRIC SHAPES -------------------
//-----------------------------------------------------
void drawFillCircle(int cx_, int cy_, int r_,  int c_ ) {
  Serial.print("Circle \t");
  Serial.print(cx_);
  Serial.print("\t");
  Serial.print(cy_);
  Serial.println("\t");
  
  // Draw a circle: center (cx_, cy_) radius (r_) color (c_)
  for (int i = dwX * int((cx_ - r_) / float(dwX)); i <= dwX * int((cx_ + r_) / float(dwX)) + 1; i += dwX) {
    if (i >= 0 && i < widthPannel) {
      for (int j = dhY * int((cy_ - r_) / float(dhY)); j <= dhY * int((cy_ + r_) / float(dhY)) + 1; j += dhY) {
        if (j >= 0 && j < heightPannel) {
          if (pow(i - cx_, 2) + pow(j - cy_, 2) <= pow(r_, 2)) {
            setPixColorXY(i, j, c_);
          }
        }
      }
    }
  }
}

void drawThinCircle(int cx_, int cy_, int r_,  int strokeWeight_, int c_ ) {
  // Draw a circle: center (cx_, cy_) radius (r_) color (c_) stroke weight (strokeWeight_)
  for (int i = dwX * int((cx_ - r_) / float(dwX)); i <= dwX * int((cx_ + r_) / float(dwX)) + 1; i += dwX) {
    for (int j = dhY * int((cy_ - r_) / float(dhY)); j <= dhY * int((cy_ + r_) / float(dhY)) + 1; j += dhY) {
      if (pow(i - cx_, 2) + pow(j - cy_, 2) - pow(r_, 2) <= strokeWeight_) {
        setPixColorXY(i, j, c_);
      }
    }
  }
}

void drawSplitScreen(float angle_, int shiftX0_, int shiftY0_, int c_) {
  // Split the screen with a line (inclined) and fill part above the line (use angle+=PI to fill part under the line)
  if (abs(cos(angle_)) > 0.001) {
    // Get ax+b=y from angle
    float a_ = tan(angle_);
    for (int i = -shiftX0_; i < widthPannel - shiftX0_; i += dwX) {
      if (cos(angle_) > 0) {
        for (int j = a_ * i; j < heightPannel - shiftY0_; j += dhY) {
          setPixColorXY(i + shiftX0_, j + shiftY0_, c_);
        }
      }
      else {
        for (int j = a_ * i; j >= -shiftY0_; j -= dhY) {
          setPixColorXY(i + shiftX0_, j + shiftY0_, c_);
        }
      }
    }
  }
  else {
    if (sin(angle_) > 0) {
      for (int i = 0; i < shiftX0_; i += dwX) {
        for (int j = 0; j < heightPannel; j += dhY) {
          setPixColorXY(i, j, c_);
        }
      }
    }
    else {
      for (int i = shiftX0_; i < widthPannel; i += dwX) {
        for (int j = 0; j < heightPannel; j += dhY) {
          setPixColorXY(i, j, c_);
        }
      }
    }
  }
}

void drawThickLine(float angle_, int shiftX0_, int shiftY0_, int strokeWeight_, int c_) {
  // Draw an inclined line, center by shiftX0_ and shiftY0_, with a thickness of strokeWeight_
  if (abs(cos(angle_)) > 0.001) {
    // Get ax+b=y from angle
    float a_ = tan(angle_);
    for (int i = -shiftX0_; i < widthPannel - shiftX0_; i += dwX) {
      for (int j = a_ * i - int(strokeWeight_ / (2.*cos(angle_))); j < a_ * i + int(strokeWeight_ / (2.*cos(angle_))); j++) {
        setPixColorXY(i + shiftX0_, j + shiftY0_, c_);
      }
    }
  }
  else {
    for (int i = shiftX0_ - int(strokeWeight_ / 2.); i < shiftX0_ + int(strokeWeight_ / 2.); i += dwX) {
      for (int j = 0; j < heightPannel; j += dhY) {
        setPixColorXY(i, j, c_);
      }
    }
  }
}

void drawThinLine(float angle_, int shiftX0_, int shiftY0_, int c_) {
  // Draw an inclined line, center by shiftX0_ and shiftY0, with a thickness of one pixel
  if (abs(cos(angle_)) > 0.001) {
    // Get ax+b=y from angle
    float a_ = tan(angle_);
    for (int i = -shiftX0_; i < widthPannel - shiftX0_; i += dwX) {
      setPixColorXY(i + shiftX0_, a_ * i + shiftY0_, c_);
    }
  }
  else {
    for (int j = 0; j < heightPannel; j += dhY) {
      setPixColorXY(shiftX0_, j, c_);
    }
  }
}

// ---------------------------------------------------------------------------------------------------
void drawThinSegment(int x0_, int y0_, float angle_, int len_, int c_) {
  if (abs(cos(angle_)) > 0.001) {
    // Get ax+b=y from angle
    float a_ = tan(angle_);
    for (int i = 0; i < len_; i += dwX) {
      float x_ = i * cos(angle_);
      setPixColorXY(x_ + x0_, a_ * x_ + y0_, c_);
    }
  }
  else {
    for (int i = 0; i < len_; i += dhY) {
      setPixColorXY(x0_, i * sin(angle_) + y0_, c_);
    }
  }
}

void drawThinSegment(int x0_, int y0_, float angle_, int len_, int dx_, int c_) {
  /*
    dx_ = offset, for example to generate the segment from the middle use: with dx_ = len_/2.
  */
  x0_ -= dx_ * cos(angle_);
  y0_ -= dx_ * sin(angle_);
  drawThinSegment(x0_, y0_, angle_, len_, c_);
}

void drawRectangle(int x0_, int y0_, int w_, int h_, float angle_, int c_) {
  for (int i = 0; i < h_; i += dwX) {
    int dx0_ = x0_ - i * sin(angle_);
    int dy0_ = y0_ + i * cos(angle_);
    drawThinSegment(dx0_, dy0_, angle_, w_, c_);
  }
}

void drawRectangle(int x0_, int y0_, int w_, int h_, int dx_, int dy_, float angle_, int c_) {
  /*
    dx_ = offset x before rotation
    dy_ = offset y before rotation
    example: use dx_ = w_/2. and dy_ = h_/2. to generate rectangle from its center
  */

  for (int i = 0; i < h_; i += dwX) {
    int di_ = i - dy_;
    int dx0_ = x0_ - di_ * sin(angle_);
    int dy0_ = y0_ + di_ * cos(angle_);
    drawThinSegment(dx0_, dy0_, angle_, w_, dx_, c_);
  }
}
// ---------------------------------------------------------------------------------------------------
