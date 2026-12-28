#include <iostream>
#include <string>
#include <filesystem>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

using namespace std;
namespace fs = std::filesystem;

int main() {
    string img_path = "test";

    if (!fs::exists(img_path) || !fs::is_directory(img_path)) {
        cerr << "Invalid directory path.\n";
        return 1;
    }    
    for (const auto& entry : fs::directory_iterator(img_path)) {
        // Skip subfolders and non-regular files
        if (!entry.is_regular_file()) continue;

        int width, height, channels;

        unsigned char* data = stbi_load(entry.path().string().c_str(), &width, &height, &channels, 3);

        if (data != nullptr) {
            cout << "Found: " << entry.path().filename() << "\n";
            // Iterate over every pixel
            for (int y = 0; y < height; ++y) {
                for (int x = 0; x < width; ++x) {
                    // Calculate the starting index of the current pixel
                    int index = (y * width + x) * channels;

                    unsigned char r = data[index + 0];
                    unsigned char g = (channels >= 2) ? data[index + 1] : 0;
                    unsigned char b = (channels >= 3) ? data[index + 2] : 0;
                    
                    // check black
                    if (r < 100 && g < 100 && b < 100) {
                        cout << "RGB at (" << x << "," << y << "): "
                                << (int)r << ", " << (int)g << ", " << (int)b << "\n";  
                    }
                    // todo calculate k mean
                    // separate files
                }
            }
            stbi_image_free(data);
        } else {
            cout << "Skipped (not a supported image): " << entry.path().filename() << "\n";
        }

    }
    return 0;
}