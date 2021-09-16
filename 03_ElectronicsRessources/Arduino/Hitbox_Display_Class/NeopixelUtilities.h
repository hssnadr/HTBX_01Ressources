#ifndef _NEOPIXUTIL_H_
#define _NEOPIXUTIL_H_

#define BRIGHTNESS 255
#define BLACK0   ((0 << 16) | (0 << 8) | 0)        // ((RED << 16) | (GREEN << 8) | BLUE)
#define WHITE255   ((255 << 16) | (255 << 8) | 255)
#define RED   ((255 << 16) | (5 << 8) | 5)
#define GREEN   ((0 << 16) | (250 << 8) | 30)
#define YELLOW ((200 << 16) | (175 << 8) | 0)
#define BLUE ((0 << 16) | (0 << 8) | 255)
#define MAGENTA ((220 << 16) | (0 << 8) | 220)

int getRGBColor(int red_, int green_, int blue_);

int getRed(int color_);
int getGreen(int color_);
int getBlue(int color_);

int colorMultiply(int color1_, int color2_);


#endif
