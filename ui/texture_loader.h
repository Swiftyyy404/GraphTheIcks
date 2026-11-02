#pragma once

//dont use the second and third parameters if you dont need em, just it is needed for sprite sheet.
unsigned int load_texture(const char* path, int* out_width = nullptr, int* out_height = nullptr);
