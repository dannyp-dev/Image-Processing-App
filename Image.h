#include <vector>
#include <string>
#include <fstream>
#include <iostream>
using namespace std;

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


struct Pixel {
  unsigned char blue;
  unsigned char green;
  unsigned char red;
};

