#pragma once
#include "Dsp.h"

namespace bob
{
struct PresetFx { float hyper, dim, drive; int type; float width, low, high; int click; };
struct Preset { const char* name; const char* genre; Params p; PresetFx fx; };

// sonido: punch grosor wave lp hp chorus | uni det sub cut reso env dec sus rel glide atk | cents nivel click wobble moog
// efectos: hyper dim drive tipo stereo graves(dB a 45 Hz) agudos(dB a 3 kHz) tipoDeClick
inline const Preset presets[] = {
 // Moog: el clasico y cuatro variaciones
 {"Moog - Clasico",       "CITY POP", {.12f,.35f,.50f,  9000,20,.00f, 2, 7,.70f, 260,.45f,3.0f,.45f,.35f,.12f,.04f,.001f,     0,.9f,.15f,0,1.f}, {0,0,0,0,      .08f,2,0,   0}},
 {"Moog - Yokohama",      "CITY POP", {.05f,.30f,.75f,  7000,20,.35f, 1, 0,.72f, 420,.20f,1.6f,.60f,.65f,.20f,.07f,.001f,     0,.9f,.08f,0,1.f}, {0,.25f,0,0,   .20f,2,0,   2}},
 {"Moog - Mug Slap",      "CITY POP", {.40f,.20f,.50f, 11000,20,.00f, 1, 0,.66f, 180,.72f,4.5f,.14f,.08f,.07f,0,.001f,        0,.9f,.45f,0,1.f}, {0,0,.22f,0,   .10f,0,3,   1}},
 {"Moog - Verano 80",     "J-POP",    {.15f,.22f,.62f, 10000,20,.55f, 3,12,.68f, 900,.30f,1.8f,.50f,.60f,.15f,0,.001f,        0,.9f,.20f,0,.6f}, {.20f,.15f,0,0, .35f,2,3,   1}},
 {"Moog - Sakura Funk",   "J-POP",    {.28f,.25f,1.0f,  8000,20,.10f, 1, 0,.62f, 350,.80f,3.8f,.22f,.20f,.09f,.03f,.001f,     0,.9f,.35f,0,.8f}, {0,.15f,.15f,1, .15f,0,2,   4}},
 // pluck, deep y wobble
 {"Pluck - Magnetico",    "POP",      {.70f,.22f,.40f,  5000,20,.12f, 1, 0,.80f, 210,.22f,3.6f,.30f,.05f,.10f,0,.001f,    -2400,.85f,.70f,0,0}, {0,.18f,.10f,0, .22f,3,1,   1}},
 {"Pluck - Electro Lima", "EDM",      {.35f,.20f,.55f, 14000,20,.20f, 5,16,.75f, 500,.30f,4.0f,.24f,.00f,.16f,0,.001f,        0,.9f,.60f,0,0}, {.35f,.25f,.18f,2, .45f,3,4,  0}},
 {"Deep - Club Lima",     "HOUSE",    {.45f,.35f,.25f,  5000,20,.00f, 1, 0,.90f, 600,.15f,1.0f,.30f,.70f,.09f,0,.001f,        0,.9f,.40f,0,0}, {0,0,.18f,1,    .00f,4,0,   4}},
 {"Deep - Terciopelo",    "RNB",      {.00f,.15f,.00f,  2500,20,.35f, 1, 0,.90f,1200,.05f,0.2f,.80f,.92f,.35f,.06f,.030f,     0,.9f,.05f,0,0}, {0,.30f,0,0,    .20f,3,0,   2}},
 {"Wobble - Goma",        "DUBSTEP",  {.10f,.45f,.75f, 10000,20,.00f, 2,10,.80f, 420,.70f,0.2f,.80f,.90f,.10f,.04f,.001f,     0,.9f,.20f,.45f,.5f}, {0,0,.50f,2,   .25f,3,2,   3}},
 // reese: cada uno con su forma, desafinado y distorsion
 {"Reese - Titan",        "DNB",      {.10f,.30f,.50f, 14000,20,.20f, 5,24,.80f,1600,.15f,0.6f,.70f,.90f,.16f,.04f,.001f,     0,.9f,.20f,0,0}, {.25f,.20f,.20f,0, .55f,3,3,  3}},
 {"Reese - Neuro",        "NEUROFUNK",{.20f,.35f,.62f,  9000,20,.10f, 3,30,.78f, 600,.75f,1.5f,.60f,.80f,.12f,.05f,.001f,     0,.9f,.30f,.12f,.5f}, {0,.20f,.55f,4, .35f,2,4,   3}},
 {"Reese - Oscuro",       "DUBSTEP",  {.08f,.50f,.30f,  3000,20,.10f, 3,20,.90f, 300,.15f,0.2f,.90f,.92f,.20f,.05f,.001f,     0,.9f,.10f,0,1.f}, {0,.20f,.20f,0, .20f,4,0,   0}},
 {"Reese - Jungla",       "JUNGLE",   {.15f,.20f,.50f, 16000,20,.00f, 2,38,.76f,2800,.30f,0.3f,.70f,.88f,.10f,.06f,.001f,     0,.9f,.25f,0,0}, {.35f,0,.35f,1,  .45f,2,4,   3}},
 {"Reese - Monstruo",     "EDM",      {.32f,.45f,.75f,  8000,20,.30f, 7,32,.85f, 900,.40f,1.4f,.55f,.80f,.18f,.05f,.001f,     0,.9f,.40f,0,0}, {.30f,.25f,.45f,3, .50f,4,2,   0}},
};
constexpr int numPresets = (int) (sizeof (presets) / sizeof (presets[0]));
}
