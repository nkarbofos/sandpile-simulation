#include "Simulation.h"

#include <iostream>

Simulation::Simulation(int64_t width, int64_t height)
{
    m_width = width;
    m_height = height;
    m_field = static_cast<uint64_t*>(std::malloc(width * height * sizeof(uint64_t)));
    for(int64_t y = 0; y < m_height; ++y) {
        for(int64_t x = 0; x < m_width; ++x) {
            m_field[y * width + x] = 0;
        }
    }
    _up_border = 0;
    _down_border = 0;
    _left_border = 0;
    _right_border = 0;

    _changed = false;
}

Simulation::~Simulation()
{
    free(m_field);
    m_field = nullptr;
}

void Simulation::MoveBorders()
{
    for(int64_t x = 0; x < m_width; ++x) {
        if(m_field[0 * m_width + x] >= 4) {
            _down_border = 1;
        }
    }
    for(int64_t y = 0; y < m_height; ++y) {
        if(m_field[y * m_width + (m_width - 1)] >= 4) {
            _right_border = 1;
        }
    }
    for(int64_t x = m_width - 1; x > -1; --x) {
        if(m_field[(m_height - 1) * m_width + x] >= 4) {
            _up_border = 1;
        }
    }
    for(int64_t y = m_height - 1; y > -1; --y) {
        if(m_field[y * m_width + 0] >= 4) {
            _left_border = 1;
        }
    }
}

void Simulation::Iterate()
{
    int64_t width2 = m_width + _left_border + _right_border;
    int64_t height2 = m_height + _up_border + _down_border;
    uint64_t* field2 = static_cast<uint64_t*>(malloc(width2 * height2 * sizeof(uint64_t)));
    for(int64_t y = 0; y < height2; ++y) {
        for(int64_t x = 0; x < width2; ++x) {
            field2[y * width2 + x] = 0;
        }
    }

    _changed = false;
    for(int64_t y1 = 0; y1 < m_height; ++y1) {
        for(int64_t x1 = 0; x1 < m_width; ++x1) {
            int64_t x2 = x1 + _left_border;
            int64_t y2 = y1 + _down_border;
            if(m_field[y1 * m_width + x1] >= 4) {
                field2[y2 * width2 + x2] += m_field[y1 * m_width + x1] - 4;
                field2[y2 * width2 + (x2 + 1)] += 1;
                field2[y2 * width2 + (x2 - 1)] += 1;
                field2[(y2 + 1) * width2 + x2] += 1;
                field2[(y2 - 1) * width2 + x2] += 1;
                
                _changed = true;
            } else {
                field2[y2 * width2 + x2] += m_field[y1 * m_width + x1];
            }
        }
    }
    free(m_field);
    m_field = field2;
    m_width = width2;
    m_height = height2;

    _up_border = 0;
    _down_border = 0;
    _left_border = 0;
    _right_border = 0;
}