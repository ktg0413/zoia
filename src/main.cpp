#include <iostream>
#include <string>
#include <filesystem>
#include <vector>
#include <queue>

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
            vector<bool> visited(width * height, false);

            for (int y = 0; y < height; ++y) {
                for (int x = 0; x < width; ++x) {

                    if (visited[y * width + x]) continue;

                    // RGB
                    int index = (y * width + x) * 3;
                    unsigned char r = data[index];
                    unsigned char g = data[index + 1];
                    unsigned char b = data[index + 2];

                    // Check black color
                    if (r < 100 && g < 100 && b < 100) {

                        // BFS
                        queue<pair<int, int>> q;
                        q.push({x, y});
                        visited[y * width + x] = true;

                        long long sumX = 0, sumY = 0;
                        int count = 0;

                        while (!q.empty()) {
                            auto [cx, cy] = q.front();
                            q.pop();

                            sumX += cx;
                            sumY += cy;
                            ++count;

                            constexpr int radius = 3;

                            for (int dy = -radius; dy <= radius; ++dy) {
                                for (int dx = -radius; dx <= radius; ++dx) {
                                    if (dx == 0 && dy == 0) continue;

                                    int nx = cx + dx;
                                    int ny = cy + dy;

                                    // Check image boundary
                                    if (nx < 0 || nx >= width ||
                                        ny < 0 || ny >= height) continue;

                                    int pos = ny * width + nx;

                                    if (visited[pos]) continue;
                                    visited[pos] = true;

                                    int i = pos * 3;

                                    if (data[i] < 100 &&
                                        data[i + 1] < 100 &&
                                        data[i + 2] < 100) {
                                        q.push({nx, ny});
                                    }
                                }
                            }
                        }

                        // Found center of dot
                        double centerX = static_cast<double>(sumX) / count;
                        double centerY = static_cast<double>(sumY) / count;
                        
                        cout << "Center: (" << centerX << ", " << centerY
                            << "), Pixels: " << count << "\n";
                    }
                }
            }

            stbi_image_free(data);
        } else {
            cout << "Skipped (not a supported image): " << entry.path().filename() << "\n";
        }

    }
    return 0;
}