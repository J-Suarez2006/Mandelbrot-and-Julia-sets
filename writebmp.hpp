#ifndef WRITE_BMP_HPP
#define WRITE_BMP_HPP

#include <iostream>
#include <fstream>
#include <cstdint>
#include <string>
#include <vector>
#include <cmath>

using namespace std::string_literals;

/* Constant expressions */
constexpr int BITMAP_FILE_HEADER_SIZE {14};
constexpr int BMP_V5_HEADER_SIZE {124};
constexpr int BMP_INFO_HEADER_SIZE {40};
constexpr uint16_t BMP_FILE_SIGNATURE {0x4d42};

struct color
{
    double r;
    double g;
    double b;

    color(double red = 0, double green = 0, double blue = 0) : r(red), g(green), b(blue) {}

    color operator*=(double t)
    {
        r *= t;
        g *= t;
        b *= t;

        return *this;
    }
};

/* Custom structs */
#pragma pack(push, 1)
struct PIXEL_COLOR
{
    uint8_t b;
    uint8_t g;
    uint8_t r;

    PIXEL_COLOR () 
    : r(0), g(0), b(0)
    {}
    PIXEL_COLOR (uint8_t red, uint8_t green, uint8_t blue)
    : r(red), g(green), b(blue)
    {}
};

struct BITMAP_FILE_HEADER
{
    uint16_t HEADER_FIELD; 
    uint32_t BMP_FILE_SIZE; 
    uint16_t BMP_RESERVED_1 {0}; 
    uint16_t BMP_RESERVED_2 {0}; 
    uint32_t BMP_OFFSET; 
};

struct BITMAP_INFO_HEADER
{
    uint32_t INFO_HEADER_SIZE;
    int32_t BMP_WIDTH;
    int32_t BMP_HEIGHT;
    uint16_t BMP_PLANES {1};
    uint16_t BMP_BIT_COUNT;
    uint32_t BMP_COMPRESSION {0};
    uint32_t BMP_SIZE_IMAGE;
    int32_t BMP_XPIXELS_PER_METER {0};
    int32_t BMP_YPIXELS_PER_METER {0};
    uint32_t BMP_CLR_USED {0};
    uint32_t BMP_CLR_IMPORTANT {0};
};
#pragma pack(pop)

inline color operator+(const color& u, const color& v)
{
    return color(u.r * v.r, u.g * v.g, u.b *v.b);
}

inline color operator*(double t, const color& u)
{
    return color(u.r * t, u.g * t, u.b * t);
}

inline color operator*(const color& v, double t)
{
    return t * v;
}


/* Writes BMP file from a pixel array */
namespace writeBMP
{
    using pixel_array = std::vector<std::vector<PIXEL_COLOR>>;
};

void writeFile(writeBMP::pixel_array pixelArray, std::string filename);
PIXEL_COLOR toPixel(const color& c);

#endif