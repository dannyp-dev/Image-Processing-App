#include "Image.h"
#include <iostream>
#include <algorithm>
using namespace std;

unsigned char clamp(float value) {
    if (value < 0.0f) return 0;
    if (value > 255.0f) return 255;
    return (unsigned char)(value + 0.5f);
}

unsigned char calculateOverlay(unsigned char bottomPixel, unsigned char topPixel) {
    float bottom = bottomPixel / 255.0f;
    float top = topPixel / 255.0f;
    float res = (bottom <= 0.5f) ? (2.0f * bottom * top) : (1.0f - 2.0f * (1.0f - bottom) * (1.0f - top));
    return clamp(res * 255.0f);
}


Image::Image() {}

void Image::read(const string& inName) {
  ifstream file(inName, ios::binary);

  if (!file.is_open()) {
    cout << "Unable to open file!" << endl;
  }

  file.read((char*)&header, sizeof(header));

  int pixelCount = header.width * header.height;

  for (int i = 0; i < pixelCount; i++) {
    Pixel p;

    file.read((char*)&p.blue, sizeof(p.blue));
    file.read((char*)&p.green, sizeof(p.green));
    file.read((char*)&p.red, sizeof(p.red));

    pixels.push_back(p);
  }
  file.close();
}

void Image::write(const string& outName) {
  ofstream outFile(outName, ios::binary);

  outFile.write((char*)&header, sizeof(header));

  for (int i = 0; i < pixels.size(); i++) {
    outFile.write((char*)&pixels[i].blue, sizeof(pixels[i].blue));
    outFile.write((char*)&pixels[i].green, sizeof(pixels[i].green));
    outFile.write((char*)&pixels[i].red, sizeof(pixels[i].red));
  }
  outFile.close();
}

Image Image::Multiply(const Image& topLayer) const {
    Image result = *this;
    for (size_t i = 0; i < pixels.size(); i++) {
        result.pixels[i].red = clamp(((this->pixels[i].red / 255.0f) * (topLayer.pixels[i].red / 255.0f)) * 255.0f);
        result.pixels[i].green = clamp(((this->pixels[i].green / 255.0f) * (topLayer.pixels[i].green / 255.0f)) * 255.0f);
        result.pixels[i].blue = clamp(((this->pixels[i].blue / 255.0f) * (topLayer.pixels[i].blue / 255.0f)) * 255.0f);
    }
    return result;
}

Image Image::Subtract(const Image& topLayer) const {
    Image result = *this;
    for (size_t i = 0; i < pixels.size(); i++) {
        result.pixels[i].red = clamp((float)this->pixels[i].red - (float)topLayer.pixels[i].red);
        result.pixels[i].green = clamp((float)this->pixels[i].green - (float)topLayer.pixels[i].green);
        result.pixels[i].blue = clamp((float)this->pixels[i].blue - (float)topLayer.pixels[i].blue);
    }
    return result;
}

Image Image::Screen(const Image& topLayer) const {
    Image result = *this;
    for (size_t i = 0; i < pixels.size(); i++) {
        result.pixels[i].red = clamp(255.0f - ((255.0f - this->pixels[i].red) * (255.0f - topLayer.pixels[i].red) / 255.0f));
        result.pixels[i].green = clamp(255.0f - ((255.0f - this->pixels[i].green) * (255.0f - topLayer.pixels[i].green) / 255.0f));
        result.pixels[i].blue = clamp(255.0f - ((255.0f - this->pixels[i].blue) * (255.0f - topLayer.pixels[i].blue) / 255.0f));
    }
    return result;
}

Image Image::Overlay(const Image& topLayer) const {
    Image result = *this;
    for (size_t i = 0; i < pixels.size(); i++) {
        // Using our new helper function instead of a lambda
        result.pixels[i].red = calculateOverlay(this->pixels[i].red, topLayer.pixels[i].red);
        result.pixels[i].green = calculateOverlay(this->pixels[i].green, topLayer.pixels[i].green);
        result.pixels[i].blue = calculateOverlay(this->pixels[i].blue, topLayer.pixels[i].blue);
    }
    return result;
}
void Image::AddToChannel(int r, int g, int b) {
    for (size_t i = 0; i < pixels.size(); i++) {
        pixels[i].red = clamp((float)pixels[i].red + r);
        pixels[i].green = clamp((float)pixels[i].green + g);
        pixels[i].blue = clamp((float)pixels[i].blue + b);
    }
}

void Image::ScaleChannel(float r, float g, float b) {
    for (size_t i = 0; i < pixels.size(); i++) {
        pixels[i].red = clamp((float)pixels[i].red * r);
        pixels[i].green = clamp((float)pixels[i].green * g);
        pixels[i].blue = clamp((float)pixels[i].blue * b);
    }
}

void Image::SplitChannels(Image& rOut, Image& gOut, Image& bOut) const {
    rOut = *this; gOut = *this; bOut = *this;
    for (size_t i = 0; i < pixels.size(); i++) {
        rOut.pixels[i].red = rOut.pixels[i].green = rOut.pixels[i].blue = this->pixels[i].red;
        gOut.pixels[i].red = gOut.pixels[i].green = gOut.pixels[i].blue = this->pixels[i].green;
        bOut.pixels[i].red = bOut.pixels[i].green = bOut.pixels[i].blue = this->pixels[i].blue;
    }
}

Image Image::CombineChannels(const Image& rLayer, const Image& gLayer, const Image& bLayer) {
    Image result = rLayer;
    for (size_t i = 0; i < result.pixels.size(); i++) {
        result.pixels[i].red = rLayer.pixels[i].red;
        result.pixels[i].green = gLayer.pixels[i].green;
        result.pixels[i].blue = bLayer.pixels[i].blue;
    }
    return result;
}

void Image::Rotate180() {
    std::reverse(pixels.begin(), pixels.end());
}