#include <iostream>
#include <string>
#include <filesystem>

#include "bfs.hpp"
#include "rgb.hpp"
#include "component.hpp"

// Read image file
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

using namespace std;
namespace fs = std::filesystem;


int main() {
    // Path setting
    string img_path = "test";

    // Path verification
    if (!fs::exists(img_path) || !fs::is_directory(img_path)) {
        cerr << "Invalid directory path.\n";
        return 1;
    }    

    // Read every files in the folder
    for (const auto& entry : fs::directory_iterator(img_path)) {
        // Skip subfolders and non-regular files
        if (!entry.is_regular_file()) continue;

        // Read a file
        int width, height, channels;
        unsigned char* data = stbi_load(entry.path().string().c_str(), &width, &height, &channels, 3);

        // Image found
        if (data != nullptr) {
            cout << "Found: " << entry.path().filename() << "\n";

            // Copy every RGB in image
            vector<RGB> image;
            image.reserve(width * height);
            for (int i = 0; i < width * height * 3; i += 3) {
                image.emplace_back(data[i], data[i + 1], data[i + 2]);
            }
            stbi_image_free(data); // free image from memory

            // Here will be every logic
            auto components = bfs::pixel(image, width, height);
            auto centers = bfs::distance(components);


            // Check results
            for (const auto& center : centers) {
                cout << "Center: (" << center.x << ", " << center.y
                    << "), Pixels: " << center.pixels << "\n";
            }

        } else { // Image not found
            cout << "Skipped (not a supported image): " << entry.path().filename() << "\n";
        } // File reading end

    } // Folder reading end
    return 0;
} // Main end