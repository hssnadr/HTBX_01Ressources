#ifndef __NEOPIXEL_MATRIX_H_
#define __NEOPIXEL_MATRIX_H_

#include <OctoWS2811.h> // reference: http://www.pjrc.com/teensy/td_libs_OctoWS2811.html
#include "NeopixelUtilities.h"
#include <math.h>

class NeopixelMatrix
{
private:
    int nStrip;    // number of led strips ensembles (one ensemble per teensy pin, see library examples for pin connections)
    int nPix;      // total number of leds
    int nPixStrip; // number of pixel per strip

    int dwX; // width between pixels in millimeters
    int dhY; // height between pixels in millimeters

    OctoWS2811 *ledMatrix = nullptr;
    long timerRefresh0;
    int dTimeRefresh = 15;

public:
    NeopixelMatrix(OctoWS2811 *ledMatrix_, int rows_, int cols_, int nStrip_, int dwX_, int dhY_);
    ~NeopixelMatrix();

    void setPixColor(int pix_, int color_);
    void setPixColor(int row_, int col_, int color_);
    void setPixColorXYmm(int x_, int y_, int c_);
    int getPixIndex(int x_, int y_);

    int rows;
    int cols;
    int width;  // width of the led pannel in millimeters
    int height; // height of the led pannel in millimeters
    int res;    // led pannel resolution (= min(dwX, dhY))

    void begin();
    void clear();
    void refresh();
    void hLine(int row_, int colStart_, int colStop_, int color_);
    void drawSegment(int x0_, int y0_, float angle_, int len_, int color_);
    void drawSegmentOffset(int x0_, int y0_, float angle_, int len_, int dx_, int color_);
    void drawCircle(int cx_, int cy_, int r_, int c_);
};

NeopixelMatrix::NeopixelMatrix(OctoWS2811 *ledMatrix_, int rows_, int cols_, int nStrip_, int dwX_, int dhY_)
{
    this->rows = rows_;
    this->cols = cols_;
    this->nStrip = nStrip_;
    this->nPix = this->rows * this->cols;

    this->dwX = dwX_;
    this->dhY = dhY_;
    this->res = dwX_;
    if (this->res > this->dhY)
    {
        this->res = this->dhY;
    }

    this->width = this->cols * this->dwX;
    this->height = this->rows * this->dhY;

    this->ledMatrix = ledMatrix_;
    this->timerRefresh0 = millis();
}

NeopixelMatrix::~NeopixelMatrix()
{
}

void NeopixelMatrix::begin()
{
    this->ledMatrix->begin();
    this->ledMatrix->show();
}

void NeopixelMatrix::clear()
{
    for (int i = 0; i < this->nPix; i++)
    {
        this->setPixColor(i, BLACK0);
    }
}

void NeopixelMatrix::refresh()
{
    if (millis() - this->timerRefresh0 >= this->dTimeRefresh)
    {
        this->ledMatrix->show();
        this->timerRefresh0 = millis();
    }
}

void NeopixelMatrix::setPixColor(int pix_, int color_)
{
    this->ledMatrix->setPixel(pix_, color_); // Set color for one pixel using its index number
}

void NeopixelMatrix::setPixColor(int row_, int col_, int color_) {
    int pix_ = this->getPixIndex(col_, row_);
    this->setPixColor(pix_, color_);
}

void NeopixelMatrix::setPixColorXYmm(int x_, int y_, int color_)
{
    // Set color for one pixel using its XY space coordinates (in millimeters)
    x_ /= this->dwX;                      // get X index
    y_ /= this->dhY;                      // get Y index
    int pix_ = this->getPixIndex(x_, y_); // get led index
    this->setPixColor(pix_, color_);
}

int NeopixelMatrix::getPixIndex(int x_, int y_)
{
    if (y_ % 2 == 0)
    {
        x_ = this->cols - x_ - 1; // X direction varies from one row to another since the grid is made as a "snake"
    }
    y_ = this->rows - y_ - 1; // the "snake" goes from up to down on the bag while its Y coordinate goes from down to up

    int pix_ = y_ * this->cols + x_;
    return pix_;
}

void NeopixelMatrix::hLine(int row_, int colStart_, int colStop_, int color_)
{
    for (int i = colStart_; i < colStop_; i++)
    {
        int pix_ = this->getPixIndex(i, row_);
        this->setPixColor(pix_, color_);
    }
}

void NeopixelMatrix::drawSegment(int x0_, int y0_, float angle_, int len_, int color_)
{
    /*
        * x0, y0: starting point coordinates
        * angle: orientation
        * len: length (+/- for direction)
    */
    if (len_ != 0)
    {
        int direction_ = len_ / abs(len_); // get direction (if length < 0)
        if (abs(cos(angle_)) > 0.001)
        {
            float a_ = tan(angle_);
            for (int i = 0; i < abs(len_); i += this->res)
            {
                float x_ = i * cos(angle_);
                x_ *= direction_;
                
                int cooX_ = x_ + x0_;
                int cooY_ = a_ * x_ + y0_;
                if(cooX_ >= 0 && cooX_ <= this->width) {
                    if(cooY_ >= 0 && cooY_ <= this->height) {
                        this->setPixColorXYmm(cooX_, cooY_, color_);
                    }
                }
            }
        }
        else
        {
            for (int i = 0; i < len_; i += this->res)
            {
                float y_ = i * sin(angle_);
                y_ *= direction_;
                this->setPixColorXYmm(x0_, y_ + y0_, color_);
            }
        }
    }
}

void NeopixelMatrix::drawSegmentOffset(int x0_, int y0_, float angle_, int len_, int dx_, int color_)
{
    /*
        dx_ = offset, for example to generate the segment from the middle use: with dx_ = len_/2.
    */
    x0_ -= dx_ * cos(angle_);
    y0_ -= dx_ * sin(angle_);
    this->drawSegment(x0_, y0_, angle_, len_, color_);
}

void NeopixelMatrix::drawCircle(int cx_, int cy_, int r_, int c_)
{
    // Draw a circle: center (cx_, cy_) radius (r_) color (c_)
    for (int i = cx_ - r_; i <= cx_ + r_; i += this->dwX)
    {
        if (i >= 0 && i < this->width)
        {
            for (int j = cy_ - r_; j <= cy_ + r_; j += dhY)
            {
                if (j >= 0 && j < this->height)
                {
                    if (pow(i - cx_, 2) + pow(j - cy_, 2) <= pow(r_, 2))
                    {
                        this->setPixColorXYmm(i, j, c_);
                    }
                }
            }
        }
    }
}

#endif //  __NEOPIXEL_MATRIX_H_
