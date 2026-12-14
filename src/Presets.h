#pragma once
#include "Dsp.h"

namespace bob
{
struct PresetFx { float hyper, dim, drive; int type; float width, low, high; int click; };
struct Preset { const char* name; const char* genre; Params p; PresetFx fx; };

// sonido: punch grosor wave lp hp chorus | uni det sub cut reso env dec sus rel glide atk | cents nivel click wobble
// efectos: hyper dim drive tipo stereo graves(dB a 45 Hz) agudos(dB a 3 kHz) tipoDeClick
inline const Preset presets[] = {
 {"Moog - Shibuya",       "CITY POP", {.22f,.35f,.50f,  6500,20,.18f, 1, 0,.72f, 380,.42f,2.6f,.28f,.45f,.10f,0,.001f,     0,.9f,.25f,0}, {0,.22f,.18f,0, .20f,3,1.5f, 1}},
 {"Moog - Yokohama",      "CITY POP", {.15f,.30f,.68f,  5200,20,.30f, 1, 0,.70f, 300,.48f,2.9f,.35f,.35f,.14f,.04f,.001f,  0,.9f,.20f,0}, {0,.30f,.15f,1, .28f,3,1,    2}},
 {"Moog - Mug Slap",      "CITY POP", {.38f,.25f,.45f,  7500,20,.12f, 1, 0,.68f, 240,.55f,3.6f,.16f,.20f,.08f,0,.001f,     0,.9f,.45f,0}, {0,.18f,.22f,0, .15f,2,2.5f, 1}},
 {"Moog - Verano 80",     "J-POP",    {.20f,.28f,.55f,  8000,20,.35f, 2, 7,.70f, 500,.35f,2.2f,.40f,.55f,.12f,0,.001f,     0,.9f,.22f,0}, {.20f,.15f,.12f,1, .30f,3,2,  1}},
 {"Moog - Sakura Funk",   "J-POP",    {.30f,.32f,.72f,  6000,20,.22f, 1, 0,.68f, 330,.58f,3.2f,.20f,.25f,.09f,.03f,.001f,  0,.9f,.35f,0}, {0,.20f,.25f,0, .18f,2,2,    4}},
 {"Pluck - Magnetico",    "POP",      {.70f,.22f,.40f,  5000,20,.12f, 1, 0,.80f, 210,.22f,3.6f,.30f,.05f,.10f,0,.001f, -2400,.85f,.70f,0}, {0,.18f,.10f,0, .22f,3,1,    1}},
 {"Pluck - Electro Lima", "EDM",      {.45f,.30f,.62f,  9000,20,.25f, 3,10,.78f, 220,.38f,3.8f,.18f,.05f,.12f,0,.001f,     0,.9f,.55f,0}, {.30f,.20f,.20f,2, .35f,4,2,  0}},
 {"Deep - Club Lima",     "HOUSE",    {.30f,.40f,.25f,  3500,20,.10f, 1, 0,.88f, 300,.25f,1.8f,.30f,.55f,.10f,0,.001f,     0,.9f,.35f,0}, {0,.15f,.20f,1, .18f,4,0,    4}},
 {"Deep - Terciopelo",    "RNB",      {.12f,.38f,.18f,  2800,20,.22f, 1, 0,.90f, 450,.12f,1.0f,.60f,.80f,.18f,.05f,.001f,  0,.9f,.18f,0}, {0,.22f,.12f,0, .20f,4,0,    2}},
 {"Wobble - Goma",        "DUBSTEP",  {.20f,.45f,.55f, 10000,20,.10f, 2,14,.82f, 420,.60f,0.3f,.80f,.90f,.10f,.04f,.001f,  0,.9f,.30f,.45f}, {.20f,0,.40f,2, .30f,4,2,    3}},
 {"Reese - Titan",        "DNB",      {.18f,.42f,.50f,  9000,20,.22f, 5,24,.82f,1400,.15f,0.8f,.70f,.90f,.16f,.04f,.001f,  0,.9f,.25f,0}, {.30f,.20f,.28f,0, .45f,4,2,  3}},
 {"Reese - Neuro",        "NEUROFUNK",{.22f,.48f,.60f,  7500,20,.18f, 3,28,.80f, 700,.60f,1.5f,.60f,.80f,.12f,.05f,.001f,  0,.9f,.30f,.12f}, {.20f,0,.50f,4, .35f,3,2.5f, 3}},
 {"Reese - Oscuro",       "DUBSTEP",  {.12f,.45f,.38f,  4000,20,.15f, 3,22,.90f, 600,.20f,0.3f,.90f,.90f,.18f,.05f,.001f,  0,.9f,.20f,0}, {0,.25f,.30f,0, .30f,4,0,    0}},
 {"Reese - Jungla",       "JUNGLE",   {.20f,.35f,.50f, 11000,20,.20f, 2,30,.80f,1500,.30f,0.6f,.70f,.85f,.10f,.06f,.001f,  0,.9f,.30f,0}, {.35f,.15f,.25f,1, .40f,3,3,  3}},
 {"Reese - Monstruo",     "EDM",      {.28f,.50f,.30f,  8000,20,.28f, 5,32,.88f,1000,.35f,1.2f,.65f,.85f,.18f,.05f,.001f,  0,.9f,.35f,0}, {.30f,.25f,.35f,2, .50f,4,2,  0}},
};
constexpr int numPresets = (int) (sizeof (presets) / sizeof (presets[0]));
}
