#pragma once

#include <cstdint>

class Image
{
public:
    Image(int64_t width, int64_t height);
    ~Image();

    unsigned char GetColor(int64_t x, int64_t y) const;
    void SetColorPixel(int64_t x, int64_t y, unsigned char color_num);
    void Export(const char* path) const;

private:
    int64_t m_width;
    int64_t m_height;
    unsigned char* m_colors;
    int64_t m_colors_size;
};
