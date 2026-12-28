#include <iostream>
#include <string>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

using namespace std;

int main() {
    int width, height, channels;

    unsigned char* data = stbi_load("test1.png", &width, &height, &channels, 3);

    if(!data) {
        cerr << "Failed to load image\n";
        return 1;
    }

    // Iterate over every pixel
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            // Calculate the starting index of the current pixel
            int index = (y * width + x) * channels;

            unsigned char r = data[index + 0];
            unsigned char g = (channels >= 2) ? data[index + 1] : 0;
            unsigned char b = (channels >= 3) ? data[index + 2] : 0;
            unsigned char a = (channels == 4) ? data[index + 3] : 255;

            cout << "RGB at (" << x << "," << y << "): "
                    << (int)r << ", " << (int)g << ", " << (int)b << "\n";            
        }
    }
    stbi_image_free(data);
    return 0;
}