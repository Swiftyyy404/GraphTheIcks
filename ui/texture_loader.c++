#include "texture_loader.h"

#include <glad/gl.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <algorithm>
#include <stdexcept>
#include <string>

unsigned int load_texture(const char* path, int* out_width, int* out_height) {
    int width, height, channels;

    stbi_set_flip_vertically_on_load(true);
    unsigned char* pixels = stbi_load(
        path, &width, &height, &channels, STBI_rgb_alpha
    );

    if (!pixels) {
        throw std::runtime_error(std::string("Failed to load texture: ") + path);
    }

    if(out_width) 
        *out_width = width;
    if(out_height)
        *out_height = height;

    unsigned int texture = 0;
    glGenTextures(1, &texture);

    int previous_texture;
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &previous_texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);

    glBindTexture(GL_TEXTURE_2D, static_cast<unsigned int>(previous_texture));

    stbi_image_free(pixels);
    return texture;
}
