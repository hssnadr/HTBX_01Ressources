#include "NeopixelUtilities.h"

int getRGBColor(int red_, int green_, int blue_) {
    return (red_ << 16) | (green_ << 8) | blue_;
}

int getRed(int color_) {
    return (color_ >> 16) & 0xFF;
}
int getGreen(int color_) {
    return (color_ >> 8) & 0xFF;
}
int getBlue(int color_) {
    return color_ & 0xFF;
}

int colorMultiply(int color1_, int color2_) {
    int red_ = getRed(color1_) * getRed(color2_) / 255.;
    int green_ = getGreen(color1_) * getGreen(color2_) / 255.;
    int blue_ = getBlue(color1_) * getBlue(color2_) / 255.;

    return getRGBColor(red_, green_, blue_);
}
