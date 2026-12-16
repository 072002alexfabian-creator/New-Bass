#pragma once
#include <array>
#include <cmath>
#include <algorithm>

// Tabla de ondas (wavetable) de 8 formas, de la mas pura a la mas brillante.
// WT POS recorre las formas y mezcla de una a la siguiente sin saltos.
namespace bobwt
{
constexpr int frames = 8, size = 2048;

inline const std::array<std::array<float, size + 1>, frames>& table()
{
    static const auto t = []
    {
        std::array<std::array<float, size + 1>, frames> tb {};
        // amplitud de cada armonico (1..24) por forma
        auto amp = [] (int f, int n) -> float
        {
            const float fn = (float) n;
            const float sgn = ((n - 1) / 2) % 2 == 0 ? 1.0f : -1.0f;
            switch (f)
            {
                case 0:  return n == 1 ? 1.0f : 0.0f;                                         // seno
                case 1:  return n % 2 ? sgn / (fn * fn) : 0.0f;                               // triangulo suave
                case 2:  return n % 2 ? (1.0f / std::pow (fn, 1.1f)) * (n == 3 ? 1.5f : 1.0f) : 0.0f;   // tubo hueco: solo impares
                case 3:  { static const float w[6] = { 1.0f, 0.5f, 0.22f, 0.12f, 0.05f, 0.02f }; return n <= 6 ? w[n - 1] : 0.0f; }   // madera calida
                case 4:  { static const float v[7] = { 0.6f, 1.0f, 0.8f, 0.35f, 0.2f, 0.1f, 0.04f }; return n <= 7 ? v[n - 1] : 0.0f; } // vocal
                case 5:  return 1.0f / fn;                                                    // sierra
                case 6:  return n % 2 ? 1.0f / fn : 0.0f;                                     // cuadrada suave
                default: return n <= 16 ? 1.0f / std::sqrt (fn) : 0.0f;                       // brillante
            }
        };
        for (int f = 0; f < frames; ++f)
        {
            float peak = 1.0e-6f;
            for (int i = 0; i < size; ++i)
            {
                float v = 0;
                for (int n = 1; n <= 24; ++n)
                {
                    const float a = amp (f, n);
                    if (a != 0.0f) v += a * std::sin (6.28318530718f * (float) n * (float) i / (float) size);
                }
                tb[(size_t) f][(size_t) i] = v;
                peak = std::max (peak, std::abs (v));
            }
            for (int i = 0; i < size; ++i) tb[(size_t) f][(size_t) i] /= peak;
            tb[(size_t) f][(size_t) size] = tb[(size_t) f][0];
        }
        return tb;
    }();
    return t;
}

// pos 0..1 recorre las 8 formas; ph es la fase 0..1
inline float sample (float pos, float ph)
{
    const auto& t = table();
    const float fp = std::min (std::max (pos, 0.0f), 1.0f) * (float) (frames - 1);
    const int f0 = std::min ((int) fp, frames - 2);
    const float ff = fp - (float) f0;
    const float x = ph * (float) size;
    const int i0 = (int) x & (size - 1);
    const float fx = x - std::floor (x);
    auto at = [&] (int f) { return t[(size_t) f][(size_t) i0] * (1.0f - fx) + t[(size_t) f][(size_t) i0 + 1] * fx; };
    return at (f0) * (1.0f - ff) + at (f0 + 1) * ff;
}
}
