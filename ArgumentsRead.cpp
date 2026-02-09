#include "ArgumentsRead.h"

#include <iostream>

int64_t StrLen(char* str)
{
    int64_t len = 0;
    while(str[len] != 0) {
        ++len;
    }

    return len;
}

bool IsNumber(char* num)
{
    if(StrLen(num) == 0) {
        return false;
    }

    int start_i = 0;
    if(StrLen(num) > 1 && num[start_i] == '-') {
        ++start_i;
    }
    bool _number = true;
    for(int64_t i = start_i; i < StrLen(num); ++i) {
        if(num[i] < '0' || '9' < num[i]) {
            _number = false;
            break;
        }
    }

    return _number;
}

bool ArgCompare(char* comp1, char* comp2)
{
    if(StrLen(comp1) != StrLen(comp2)) {
        return false;
    }
    bool res = true;
    for(int64_t i = 0; i < StrLen(comp1); ++i) {
        if(comp1[i] != comp2[i]) {
            res = false;
            break;
        }
    }

    return res;
}

int64_t set_parameters(int64_t argc, char* argv[], char*& input_path, char*& output_path, int64_t& iter_num, int64_t& freq)
{
    if (argc <= 1) {
        std::cout << "Error 1: Not enough arguments \n";
        return -1;
    }
    int64_t idx = 0;
    char* comp1;
    char* comp2;
    while(idx < argc-1) {
        ++idx;
        bool _processed = false;

        comp1 = static_cast<char*>("-i");
        comp2 = static_cast<char*>("--input");
        if(ArgCompare(argv[idx], comp1) || ArgCompare(argv[idx], comp2)) {
            ++idx;
            if(idx == argc) {
                std::cout << "Error 2: parameter '" << argv[idx-1] << "' has no or invalid arguments \n";
                return -2;
            }
            input_path = argv[idx];

            _processed = true;
            continue;
        }

        comp1 = static_cast<char*>("-o");
        comp2 = static_cast<char*>("--output");
        if(ArgCompare(argv[idx], comp1) || ArgCompare(argv[idx], comp2)) {
            ++idx;
            if(idx == argc) {
                std::cout << "Error 2: parameter '" << argv[idx-1] << "' has no or invalid arguments \n";
                return -2;
            }
            output_path = argv[idx];
            
            _processed = true;
            continue;
        }

        comp1 = static_cast<char*>("-m");
        comp2 = static_cast<char*>("--max-iter");
        if(ArgCompare(argv[idx], comp1) || ArgCompare(argv[idx], comp2)) {
            ++idx;
            if(idx == argc || !IsNumber(argv[idx])) {
                std::cout << "Error 2: parameter '" << argv[idx-1] << "' has no or invalid arguments \n";
                return -2;
            }
            iter_num = strtoll(argv[idx], NULL, 10);

            _processed = true;
            continue;
        }

        comp1 = static_cast<char*>("-f");
        comp2 = static_cast<char*>("--freq");
        if(ArgCompare(argv[idx], comp1) || ArgCompare(argv[idx], comp2)) {
            ++idx;
            if(idx == argc || !IsNumber(argv[idx]) || argv[idx][0] == '-') {
                std::cout << "Error 2: parameter '" << argv[idx-1] << "' has no or invalid arguments \n";
                return -2;
            }
            freq = strtoll(argv[idx], NULL, 10);

            _processed = true;
            continue;
        }

        if(!_processed) {
            std::cout << "Error 3: parameter '" << argv[idx] << "' is invalid \n";
            return -3;
        }
    }

    return 0;
}
