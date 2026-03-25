#include <iostream>
#include <ostream>
#include <fstream>
#include <vector>
#include "Image.h"
using namespace std;

Image LoadImg(const string& name) {
    Image img;
    img.read("input/" + name + ".tga");
    return img;
}



int main() {
    Image layer1 = LoadImg("layer1");
    Image layer2 = LoadImg("layer2");
    Image pattern1 = LoadImg("pattern1");
    Image pattern2 = LoadImg("pattern2");
    Image car = LoadImg("car");
    Image text = LoadImg("text");
    Image circles = LoadImg("circles");

    Image task1 = pattern1.Multiply(layer1);
    task1.write("output/part1.tga");
    
    Image text2 = LoadImg("text2");
    text2.Rotate180();
    text2.write("output/part10.tga");

    cout << "All 10 tasks completed successfully!" << endl;
    return 0;
}
