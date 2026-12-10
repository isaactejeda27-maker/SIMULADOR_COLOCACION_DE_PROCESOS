
#pragma once

#include <SFML/Graphics.hpp>

#include <cmath>
#include <cstdint>

inline sf::Color hsvAColor(float h, float s, float v)
{
    const float c = v * s;
    const float hp = std::fmod(h, 360.f) / 60.f;
    const float x = c * (1.f - std::fabs(std::fmod(hp, 2.f) - 1.f));

    float r = 0.f, g = 0.f, b = 0.f;
    if(hp < 1.f) { 
        r = c; g = x; 
    }else if(hp < 2.f) {
        r = x; g = c; 
    }else if (hp < 3.f) {
        g = c; b = x; 
    }else if (hp < 4.f) {
        g = x; b = c;
    }else if (hp < 5.f) { 
        r = x; b = c; 
    }else{ 
        r = c; b = x; 
    }

    const float m = v - c;
    return sf::Color(static_cast<std::uint8_t>((r + m) * 255.f), static_cast<std::uint8_t>((g + m) * 255.f), static_cast<std::uint8_t>((b + m) * 255.f));
}

inline sf::Color colorProceso(int id)
{
    const float tono = 185.f + std::fmod(id * 37.f, 80.f);
    const float brillo = 0.60f + 0.12f * static_cast<float>(id % 3);
    return hsvAColor(tono, 0.55f, brillo);
}