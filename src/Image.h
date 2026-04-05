#pragma once
#include <vector>
#include <string>
#include <fstream>
using namespace std;

#pragma pack(push, 1) 
struct Header {
  char idLength;
  char colorMapType;
  char dataTypeCode;
  short colorMapOrigin;
  short colorMapLength;
  char colorMapDepth;
  short xOrigin;
  short yOrigin;
  short width;
  short height;
  char bitsPerPixel;
  char imageDescriptor;
};
#pragma pack(pop)

struct Pixel {
  unsigned char blue;
  unsigned char green;
  unsigned char red;
};


class Image {
private:
    string imageName;
    

public:
    Header header;
    vector<Pixel> pixels;
    Image();
    void read(const string& inName);
    void write(const string& outName);

    Image Multiply(const Image& topLayer) const;
    Image Subtract(const Image& topLayer) const;
    Image Screen(const Image& topLayer) const;
    Image Overlay(const Image& topLayer) const;
    
    void AddToChannel(int r, int g, int b);
    void ScaleChannel(float r, float g, float b);
    
    void SplitChannels(Image& rOut, Image& gOut, Image& bOut) const;
    static Image CombineChannels(const Image& rLayer, const Image& gLayer, const Image& bLayer);
    void Rotate180();
};