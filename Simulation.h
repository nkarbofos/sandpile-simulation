#pragma once

#include <cstdint>

class Simulation
{
public:
    Simulation(int64_t width, int64_t height);
    ~Simulation();

    void Iterate();
    void MoveBorders();

    uint64_t* m_field;
    int64_t m_width;
    int64_t m_height;
    bool _changed;

private:
    int64_t _up_border;
    int64_t _down_border;
    int64_t _left_border;
    int64_t _right_border;
};
