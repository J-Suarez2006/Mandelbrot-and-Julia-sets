#include <iostream>
#include <fstream>
#include <cstdint>
#include <string>
#include <vector>
#include <cmath>

#include "writebmp.hpp"

PIXEL_COLOR toPixel(const color& c)
{
    auto clamp = [](double x)
    {
        if (x > 1) return 1.0;
        if (x < 0) return 0.0;
        return x;
    };

    return PIXEL_COLOR
    (
        static_cast<uint8_t>(clamp(c.r) * 255.99),
        static_cast<uint8_t>(clamp(c.g) * 255.99),
        static_cast<uint8_t>(clamp(c.b) * 255.99)
    );
}

void writeFile(writeBMP::pixel_array pixelArray, std::string filename)
{
    std::ofstream outfile(filename + ".bmp"s, std::ios::binary);

    BITMAP_FILE_HEADER newfileheader;
    BITMAP_INFO_HEADER newinfoheader;

    int bytes_per_pixel {sizeof(PIXEL_COLOR)};
    auto img_width {pixelArray[0].size()};
    auto img_height {pixelArray.size()};
    auto unpadded_row_size{img_width * bytes_per_pixel};
    auto padded_row_size {(unpadded_row_size + 3) & (~3)};
    auto img_size {padded_row_size * img_height};
    
    newfileheader.HEADER_FIELD = BMP_FILE_SIGNATURE;
    newfileheader.BMP_FILE_SIZE = sizeof(newfileheader) + sizeof(newinfoheader) + img_size;
    newfileheader.BMP_OFFSET = sizeof(newfileheader) + sizeof(newinfoheader);

    newinfoheader.INFO_HEADER_SIZE = sizeof(newinfoheader);
    newinfoheader.BMP_WIDTH = img_width;
    newinfoheader.BMP_HEIGHT = img_height;
    newinfoheader.BMP_BIT_COUNT = bytes_per_pixel * 8;
    newinfoheader.BMP_SIZE_IMAGE = img_size;

    // Writing BMP headers to BMP
    outfile.write(reinterpret_cast<const char*>(&newfileheader), sizeof(newfileheader));
    outfile.write(reinterpret_cast<const char*>(&newinfoheader), sizeof(newinfoheader));

    // Calculated necessary padding per row
    std::vector<uint8_t> padding(padded_row_size - unpadded_row_size, 0);

    // Iterates through pixel array and writes information to BMP
    for (int y = 0; y < img_height; ++y)
    {
        const std::vector<PIXEL_COLOR>& row = pixelArray[y];
        outfile.write(reinterpret_cast<const char*>(row.data()), unpadded_row_size);

        if (!padding.empty())
        {
            outfile.write(reinterpret_cast<const char*>(padding.data()), padding.size());
        }
    }

    outfile.close();
}