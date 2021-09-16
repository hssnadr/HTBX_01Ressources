#ifndef __NEOPIXEL_MATRIX_H_
#define __NEOPIXEL_MATRIX_H_

#include <OctoWS2811.h> // reference: http://www.pjrc.com/teensy/td_libs_OctoWS2811.html

class NeopixelMatrix
{
private:
    int rows;
    int cols;

    int nStrip;    // number of led strips ensembles (one ensemble per teensy pin, see library examples for pin connections)
    int nPix;      // total number of leds
    int nPixStrip; // number of pixel per strip

    int dwX; // width between pixels in millimeters
    int dhY; // height between pixels in millimeters
    int widthPannel;
    int heightPannel;

    OctoWS2811 *ledMatrix;

public:
    NeopixelMatrix(OctoWS2811 *ledMatrix_, int rows_, int cols_, int nStrip_, int dwX_, int dhY_);
    ~NeopixelMatrix();

    void setPixColor(int pix_, int col_);
    void setPixColorXY(int x_, int y_, int c_);
    int getPixIndex(int x_, int y_);
};

NeopixelMatrix::NeopixelMatrix(OctoWS2811 *ledMatrix_, int rows_, int cols_, int nStrip_, int dwX_, int dhY_)
{
    this->rows = rows_;
    this->cols = cols_;
    this->nStrip = nStrip_;
    this->nPix = this->rows * this->cols;

    this->ledMatrix = ledMatrix_;
}

NeopixelMatrix::~NeopixelMatrix() {
}

void NeopixelMatrix::setPixColor(int pix_, int col_)
{
    // Set color for one pixel using its index number
    this->ledMatrix->setPixel(pix_, col_);
}

void NeopixelMatrix::setPixColorXY(int x_, int y_, int c_)
{
    // Set color for one pixel using its XY space coordinates (in millimeters)
    // Calculate the pixel index into the whole strip from its coordinates in millimeters
    x_ /= this->dwX; // get X index
    y_ /= this->dhY; // get Y index
    int pix_ = this->getPixIndex(x_, y_);
    this->setPixColor(pix_, c_);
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

#endif //  __NEOPIXEL_MATRIX_H_
