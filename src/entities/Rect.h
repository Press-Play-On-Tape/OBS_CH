#pragma once

class Rect {

    public:

        int16_t x;      
        int16_t y;      
        uint8_t width;  
        uint8_t height; 

        Rect() = default;

        constexpr Rect(int x, int y, uint8_t width, uint8_t height)
            : x(static_cast<int16_t>(x)), y(static_cast<int16_t>(y)), width(width), height(height)
        {   }

 };
