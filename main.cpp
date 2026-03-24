#include <iostream>
#include <ostream>
#include <fstream>
#include <vector>
#include "Image.h"
using namespace std;

int main() {
    Image image;
    image.read("input/the_dress.tga");
    image.write("output/out.tga");
    return 0;
}
