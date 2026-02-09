#include "bmp.h"
#include "Simulation.h"
#include "ArgumentsRead.h"

#include <iostream>
#include <cstdint>
#include <filesystem> 
#include <fstream> 

void ConvertSimulationImage(Simulation& simulation, Image& image)
{
    for(int64_t y = 0; y < simulation.m_height; ++y) {
        for(int64_t x = 0; x < simulation.m_width; ++x) {
            int64_t color_num = std::min(simulation.m_field[y * simulation.m_width + x], (uint64_t)(4));
            image.SetColorPixel(x, y, color_num);
        }
    }
}

int main(int argc, char* argv[])
{
    char* input_path = 0;
    char* output_path = 0;
    int64_t iter_num = -1;
    int64_t freq = 0;
    int64_t error_code = set_parameters(argc, argv, input_path, output_path, iter_num, freq);
    if(error_code != 0) {
        return -1;
    }
    if(input_path == 0) {
        std::cout << "Error 4: no input parameter stated \n";
        return -1;
    }
    if(output_path == 0) {
        std::cout << "Error 5: no output parameter stated \n";
        return -1;
    }

    uint16_t min_x = -1;
    uint16_t max_x = 0;
    uint16_t min_y = -1;
    uint16_t max_y = 0;
    std::ifstream input;
    input.open(input_path);
    if(input.is_open() == 0) {
        std::cout << "Error 6: Input file '" << input_path << "' is not found \n";
        return -1;
    }
    while(!input.eof()) {
        int64_t x;
        int64_t y;
        uint64_t pile;
        input >> x >> y >> pile;
        x += ((1 << (sizeof(uint16_t) * 8)) / 2);
        y += ((1 << (sizeof(uint16_t) * 8)) / 2);
        if(min_x > x) {
            min_x = x;
        }
        if(max_x < x) {
            max_x = x;
        }
        if(min_y > y) {
            min_y = y;
        }
        if(max_y < y) {
            max_y = y;
        }
    }

    int64_t initial_width = max_x - min_x + 1;
    int64_t initial_height = max_y - min_y + 1;
    Simulation simulation(initial_width, initial_height);
    input.seekg(0, input.beg);
    while(!input.eof()) {
        int64_t x;
        int64_t y;
        uint64_t pile;
        input >> x >> y >> pile;
        x += ((1 << (sizeof(uint16_t) * 8)) / 2);
        y += ((1 << (sizeof(uint16_t) * 8)) / 2);
        x -= min_x;
        y -= min_y;
        simulation.m_field[y * simulation.m_width + x] += pile;
    }
    input.close();

    if(std::filesystem::is_directory(output_path) == false) {
        std::cout << "Error 7: Output file '" << output_path << "' is not found \n";
        return -1;
    }
    std::filesystem::current_path(output_path);
    char file_name_sample[100];
    sprintf(file_name_sample, "Image%d.bmp", 0);

    simulation.MoveBorders();
    bool _export_last_iter = true;
    int64_t iter;
    for(iter = 1; iter != iter_num + 1; ++iter) {
        simulation.Iterate();
        simulation.MoveBorders();
        if(!simulation._changed) {
            break;
        }
        if(freq != 0 && iter % freq == 0) {
            Image image(simulation.m_width, simulation.m_height);
            ConvertSimulationImage(simulation, image);
            sprintf(file_name_sample, "Image%d.bmp", static_cast<int>(iter));
            image.Export(file_name_sample);
            _export_last_iter = false;
        } else {
            _export_last_iter = true;
        }
    }

    if(_export_last_iter) {
        Image image(simulation.m_width, simulation.m_height);
        ConvertSimulationImage(simulation, image);
        sprintf(file_name_sample, "Image%d.bmp",  static_cast<int>(iter - 1));
        image.Export(file_name_sample);
    }

    return 0;
}
