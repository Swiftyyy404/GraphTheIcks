#pragma once
#include <glm/glm.hpp>
#include <stb_truetype.h>
#include <ui/RectangleRenderer.h>

class TextRenderer {
    private:
        static const int ATLAS_SIZE = 512; //512x512 pixel atlas
        static const int FIRST_CHAR = 32; //awel character is an empty space (ASCII 32)
        static const int NUM_CHARS = 95; //no. character that are printable in ASCII Table.

        unsigned int atlasTexture = 0;
        stbtt_bakedchar chars[NUM_CHARS]; //the info about each character in the atlas (position, offset, advance)
        float lineHeight;
    
    public:
        TextRenderer(const char* fontPath, float pixelHeight);
        void exterminate();

        TextRenderer(const TextRenderer &) = delete;
        TextRenderer &operator=(const TextRenderer &) = delete;

        // (x,y) is the bottom left corner of the text ("a" and "b" will be drawn above this point, but "g" and "p" will be drawn below it)
        void draw(RectangleRenderer &renderer, const char* text, float x, float y, const glm::vec4 &color = glm::vec4(1.0f));

        float measureWidth(const char* text) const;
};