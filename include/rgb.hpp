#pragma once

class RGB {
public:
    // Pixel's RGB
    unsigned char r, g, b;
    RGB(unsigned char r, unsigned char g, unsigned char b)
        : r(r), g(g), b(b) {}

    // Check black pixels
    bool isBlack(int threshold = 100) const {
        return r < threshold &&
               g < threshold &&
               b < threshold;
    }
};