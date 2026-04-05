#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "Image.h"
using namespace std;

void PrintHelp() {
    cout << "Project 2: Image Processing, Spring 2026\n" << endl;
    cout << "Usage:" << endl;
    cout << "\t./project2.out [output] [firstImage] [method] [...]" << endl;
}

bool EndsWithTga(const string& filename) {
    if (filename.length() < 4) return false;
    return filename.substr(filename.length() - 4) == ".tga";
}

bool FileExists(const string& filename) {
    ifstream file(filename, ios::binary);
    return file.is_open();
}

bool IsValidInt(const string& str) {
    try {
        size_t pos;
        stoi(str, &pos);
        return pos == str.length();
    } catch (...) {
        return false;
    }
}

int main(int argc, char* argv[]) {
    if (argc == 1 || (argc == 2 && string(argv[1]) == "--help")) {
        PrintHelp();
        return 0;
    }

    string outputFile = argv[1];
    if (!EndsWithTga(outputFile)) {
        cout << "Invalid file name." << endl;
        return 0;
    }

    if (argc == 2) {
        cout << "Invalid file name." << endl;
        return 0;
    }

    string sourceFile = argv[2];
    if (!EndsWithTga(sourceFile)) {
        cout << "Invalid file name." << endl;
        return 0;
    }
    if (!FileExists(sourceFile)) {
        cout << "File does not exist." << endl;
        return 0;
    }

    Image trackingImage;
    trackingImage.read(sourceFile);

    int i = 3; 
    while (i < argc) {

        string method = argv[i];

        if (method == "flip") {
            trackingImage.Rotate180();
            i += 1;
        }
        else if (method == "onlyred") {
            Image r, g, b;
            trackingImage.SplitChannels(r, g, b);
            trackingImage = r;
            i += 1;
        }
        else if (method == "onlygreen") {
            Image r, g, b;
            trackingImage.SplitChannels(r, g, b);
            trackingImage = g;
            i += 1;
        }
        else if (method == "onlyblue") {
            Image r, g, b;
            trackingImage.SplitChannels(r, g, b);
            trackingImage = b;
            i += 1;
        }
        else if (method == "multiply" || method == "subtract" || method == "overlay" || method == "screen") {
            if (i + 1 >= argc) {
                cout << "Missing argument." << endl;
                return 0;
            }
            
            string nextImageFile = argv[i + 1];
            if (!EndsWithTga(nextImageFile)) {
                cout << "Invalid argument, invalid file name." << endl;
                return 0;
            }
            if (!FileExists(nextImageFile)) {
                cout << "Invalid argument, file does not exist." << endl;
                return 0;
            }

            Image nextImage;
            nextImage.read(nextImageFile);
            
            if (method == "multiply") {
                trackingImage = trackingImage.Multiply(nextImage);
            } else if (method == "subtract") {
                trackingImage = trackingImage.Subtract(nextImage);
            } else if (method == "overlay") {
                trackingImage = trackingImage.Overlay(nextImage);
            } else if (method == "screen") {
                trackingImage = trackingImage.Screen(nextImage);
            }
            i += 2;
        }
        else if (method == "combine") {
            if (i + 2 >= argc) {
                cout << "Missing argument." << endl;
                return 0;
            }
            
            string greenFile = argv[i + 1];
            if (!EndsWithTga(greenFile)) {
                cout << "Invalid argument, invalid file name." << endl;
                return 0;
            }
            if (!FileExists(greenFile)) {
                cout << "Invalid argument, file does not exist." << endl;
                return 0;
            }

            string blueFile = argv[i + 2];
            if (!EndsWithTga(blueFile)) {
                cout << "Invalid argument, invalid file name." << endl;
                return 0;
            }
            if (!FileExists(blueFile)) {
                cout << "Invalid argument, file does not exist." << endl;
                return 0;
            }
            
            Image greenImg, blueImg;
            greenImg.read(greenFile);
            blueImg.read(blueFile);
            
            trackingImage = Image::CombineChannels(trackingImage, greenImg, blueImg);
            i += 3;
        }
        else if (method == "addred" || method == "addgreen" || method == "addblue" || method == "scalered" || method == "scalegreen" || method == "scaleblue") {
             if (i + 1 >= argc) {
                cout << "Missing argument." << endl;
                return 0;
            }
            
            string amountStr = argv[i + 1];
            if (!IsValidInt(amountStr)) {
                cout << "Invalid argument, expected number." << endl;
                return 0;
            }

            int amount = stoi(amountStr); 
            
            if (method == "addred") {
                trackingImage.AddToChannel(amount, 0, 0);
            } else if (method == "addgreen") {
                trackingImage.AddToChannel(0, amount, 0);
            } else if (method == "addblue") {
                trackingImage.AddToChannel(0, 0, amount);
            } else if (method == "scalered") {
                trackingImage.ScaleChannel((float)amount, 1.0f, 1.0f);
            } else if (method == "scalegreen") {
                trackingImage.ScaleChannel(1.0f, (float)amount, 1.0f);
            } else if (method == "scaleblue") {
                trackingImage.ScaleChannel(1.0f, 1.0f, (float)amount);
            }
            i += 2;
        } else {
            cout << "Invalid method name." << endl;
            return 0;
        }
    }

    trackingImage.write(outputFile);

    return 0;
}