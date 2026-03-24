#include "Image.h"
#include <iostream>
using namespace std;


Image::Image() {

}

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

