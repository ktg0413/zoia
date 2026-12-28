#include <iostream>
#include <string>
#include <filesystem>

// BFS
#include <vector>
#include <queue>

// Read image file
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

using namespace std;
namespace fs = std::filesystem;

// For averaging center
struct Component {
    double x, y;
    long long pixels;
};
vector<Component> components;
vector<Component> centers;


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

            // To prevent re-calculating BFS
            vector<bool> visited(width * height, false);

            // Iterate over every pixel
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

                            // Check 3 pixels around
                            constexpr int radius = 3;
                            for (int dy = -radius; dy <= radius; ++dy) {
                                for (int dx = -radius; dx <= radius; ++dx) {
                                    if (dx == 0 && dy == 0) continue;

                                    int nx = cx + dx;
                                    int ny = cy + dy;

                                    // Check image boundary
                                    if (nx < 0 || nx >= width ||
                                        ny < 0 || ny >= height) continue;

                                    int pos = ny * width + nx; // fold int values to put it in visited array

                                    if (visited[pos]) continue;
                                    visited[pos] = true;

                                    int i = pos * 3; // unfold value
                                    
                                    // Check only black pixels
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
                        
                        components.push_back({centerX, centerY, count});
                    }
                }
            } // Pixel reading end

            // Averaging center
            constexpr double maxDistance = 300.0;
            vector<bool> grouped(components.size(), false);
            for (size_t i = 0; i < components.size(); ++i) {
                if (grouped[i]) continue;

                queue<size_t> q;
                q.push(i);
                grouped[i] = true;

                double sumX = 0.0;
                double sumY = 0.0;
                long long totalPixels = 0;

                while (!q.empty()) {
                    size_t current = q.front();
                    q.pop();

                    const auto& a = components[current];

                    sumX += a.x * a.pixels;
                    sumY += a.y * a.pixels;
                    totalPixels += a.pixels;

                    for (size_t j = 0; j < components.size(); ++j) {
                        if (grouped[j]) continue;

                        const auto& b = components[j];

                        double dx = a.x - b.x;
                        double dy = a.y - b.y;

                        if (dx * dx + dy * dy <= maxDistance * maxDistance) {
                            grouped[j] = true;
                            q.push(j);
                        }
                    }
                }

                centers.push_back({
                    sumX / totalPixels,
                    sumY / totalPixels,
                    totalPixels
                });
            } // Averaging end

            // Check results
            for (const auto& center : centers) {
                cout << "Center: (" << center.x << ", " << center.y
                    << "), Pixels: " << center.pixels << "\n";
            }

            stbi_image_free(data);
            
        } else { // Image not found
            cout << "Skipped (not a supported image): " << entry.path().filename() << "\n";
        } // File reading end

    } // Folder reading end
    return 0;
} // Main end