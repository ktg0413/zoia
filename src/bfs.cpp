#include "bfs.hpp"
#include "rgb.hpp"
#include <queue>

using namespace std;

// I decided to use bfs instead of k-mean
// because there will be only 4 dots in image separately
// Maybe k-mean would be faster than this(need benchmark test)
namespace bfs {
    namespace {
        template <typename GetNeighbors, typename Process>

        void bfs(size_t start,
                 vector<bool>& visited,
                 GetNeighbors getNeighbors,
                 Process process) {

            queue<size_t> q;
            q.push(start);
            visited[start] = true;
            
            while (!q.empty()) {
                size_t current = q.front();
                q.pop();

                // coordinates sum updates
                process(current);

                // Search neighbors
                getNeighbors(current, [&](size_t next) {
                    if (visited[next]) return;

                    visited[next] = true;
                    q.push(next);
                });
            }
        }
    } // bfs template end

    // BFS to find pixels
    vector<Component> pixel(
        const vector<RGB>& pixels,
        int width,
        int height,
        int radius,
        int threshold
    ){
        // To prevent re-calculating BFS
        vector<bool> visited(width * height, false);

        // To contain black pixels
        vector<Component> components;

        // Iterate over every pixel
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                // pixel index
                int pos = y * width + x;

                if (visited[pos]) continue;

                // Skip non-black pixels
                if (!pixels[pos].isBlack(threshold)) continue;

                // For Process
                long long sumX = 0, sumY = 0;
                long long count = 0;
                
                // BFS starts
                bfs(pos, visited,

                    // GetNeighbors
                    [&](size_t current, auto push) {
                        int cx = current % width;
                        int cy = current / width;

                        // Check radius pixels around
                        for (int dy = -radius; dy <= radius; ++dy) {
                            for (int dx = -radius; dx <= radius; ++dx) {
                                int nx = cx + dx;
                                int ny = cy + dy;

                                // Check image boundary
                                if (nx < 0 || nx >= width ||
                                    ny < 0 || ny >= height) continue;

                                int next = ny * width + nx;// fold int values to put it in visited array
                                
                                // Check only black pixels
                                if (pixels[next].isBlack(threshold)) {
                                    push(next);
                                }
                            }
                        }
                    },

                    // Process
                    // To find dot's pixels
                    [&](size_t current) {
                        sumX += current % width;
                        sumY += current / width;
                        ++count;
                    }
                );

                // Found center of dot
                components.push_back({
                    static_cast<double>(sumX) / count,
                    static_cast<double>(sumY) / count,
                    count
                });
            }
        }
        return components;
    } // BFS to find pixels end

    // BFS to find averaged center
    vector<Component> distance(
        const std::vector<Component>& components,
        double maxDistance
    ){
        vector<bool> grouped(components.size(), false);
        vector<Component> centers;

        // Iterate over every black dots we've found
        for (size_t i = 0; i < components.size(); ++i) {
            if (grouped[i]) continue;

            // For process
            double sumX = 0, sumY = 0;
            long long totalPixels = 0;

            // BFS starts
            bfs(i, grouped,

                // GetNeighbors
                [&](size_t current, auto push) {
                    const auto& a = components[current];

                    // Every pixels in the dot
                    for (size_t j = 0; j < components.size(); ++j) {
                        if (grouped[j]) continue;

                        const auto& b = components[j];

                        // move
                        double dx = a.x - b.x;
                        double dy = a.y - b.y;

                        // Dot boundary
                        if (dx * dx + dy * dy <= maxDistance * maxDistance) {
                            push(j);
                        }
                    }
                },

                // Process
                // To Find averaged center
                [&](size_t current) {
                    const auto& a = components[current];

                    sumX += a.x * a.pixels;
                    sumY += a.y * a.pixels;
                    totalPixels += a.pixels;
                }
            );

            // Averaged centers
            centers.push_back({
                sumX / totalPixels,
                sumY / totalPixels,
                totalPixels
            });
        }
        return centers;
    } // BFS to find averaged center end
}