#include "bmp.h"

#include <fstream>

Image::Image(int64_t width, int64_t height)
{
    m_width = width;
    m_height = height;
    m_colors_size = m_height * (m_width + 1) / 2;
    m_colors = static_cast<unsigned char*>(malloc(m_colors_size));
    for(int64_t i = 0; i < m_colors_size; ++i) {
        m_colors[i] = 0;
    }
}

Image::~Image()
{
    free(m_colors);
    m_colors = nullptr;
}

unsigned char Image::GetColor(int64_t x, int64_t y) const
{
    unsigned char res = m_colors[y * ((m_width + 1) / 2) + x / 2];
    if(x % 2 == 0) {
        return res / (1 << 4);
    } else {
        return res % (1 << 4);
    }
}

void Image::SetColorPixel(int64_t x, int64_t y, unsigned char colorNum)
{
    int64_t idx = y * ((m_width + 1) / 2) + x / 2;
    if(x % 2 == 0) {
        m_colors[idx] &= static_cast<unsigned char>((1 << 4) - 1);
        m_colors[idx] += static_cast<unsigned char>(colorNum * (1 << 4));
    } else {
        m_colors[idx] &= static_cast<unsigned char>(~((1 << 4) - 1));
        m_colors[idx] += static_cast<unsigned char>(colorNum);
    }
}

void Image::Export(const char* kPath) const
{
    std::ofstream f;
    f.open(kPath, std::ios::out | std::ios::binary);

    unsigned char bmp_pad[3] = {0,0,0};
    const int64_t kPaddingAmount = (4 - (((m_width + 1) / 2) % 4)) % 4;


    const int64_t kFileHeaderSize = 14;
    const int64_t kInformationHeaderSize = 40;
    const int64_t kColorPaletteSize = 20;
    const int64_t kFileSize = kFileHeaderSize + kInformationHeaderSize + kColorPaletteSize + m_colors_size + kPaddingAmount * m_height;

    unsigned char file_header[kFileHeaderSize] = {};

    //file type
    file_header[0] = 'B';
    file_header[1] = 'M';
    //file size
    file_header[2] = kFileSize;
    file_header[3] = kFileSize >> 8;
    file_header[4] = kFileSize >> 16;
    file_header[5] = kFileSize >> 24;

    //pixel data offset
    file_header[10] = kFileHeaderSize + kInformationHeaderSize + kColorPaletteSize;
    file_header[11] = 0;
    file_header[12] = 0;
    file_header[13] = 0;


    unsigned char information_header[kInformationHeaderSize] = {};

    //header size
    information_header[0] = kInformationHeaderSize;
    information_header[1] = 0;
    information_header[2] = 0;
    information_header[3] = 0;
    //image width
    information_header[4] = m_width;
    information_header[5] = m_width >> 8;
    information_header[6] = m_width >> 16;
    information_header[7] = m_width >> 24;
    //image height
    information_header[8] = m_height;
    information_header[9] = m_height >> 8;
    information_header[10] = m_height >> 16;
    information_header[11] = m_height >> 24;
    //planes
    information_header[12] = 1;
    information_header[13] = 0;
    //bits per pixel (RGB)
    information_header[14] = 4;
    information_header[15] = 0;
    //total colors
    information_header[32] = 5;
    information_header[33] = 0;
    information_header[34] = 0;
    information_header[35] = 0;


    unsigned char color_palette[kColorPaletteSize] = {};

    //0 color (white)
    color_palette[0] = 255;
    color_palette[1] = 255;
    color_palette[2] = 255;
    color_palette[3] = 255;
    //1 collor (green)
    color_palette[4] = 0;
    color_palette[5] = 255;
    color_palette[6] = 0;
    color_palette[7] = 255;
    //2 color (yellow)
    color_palette[8] = 0;
    color_palette[9] = 255;
    color_palette[10] = 255;
    color_palette[11] = 255;
    //3 color (purple)
    color_palette[12] = 255;
    color_palette[13] = 0;
    color_palette[14] = 255;
    color_palette[15] = 255;
    //4 color (black)
    color_palette[16] = 0;
    color_palette[17] = 0;
    color_palette[18] = 0;
    color_palette[19] = 255;
    

    f.write(reinterpret_cast<char*>(file_header), kFileHeaderSize);
    f.write(reinterpret_cast<char*>(information_header), kInformationHeaderSize);
    f.write(reinterpret_cast<char*>(color_palette), kColorPaletteSize);

    for(int64_t y = 0; y < m_height; ++y) {
        for(int64_t x = 0; x < (m_width + 1) / 2; ++x) {
            f << m_colors[y * ((m_width + 1) / 2) + x];
        }
        f.write(reinterpret_cast<char*>(bmp_pad), kPaddingAmount);
    }

    f.close();
}
