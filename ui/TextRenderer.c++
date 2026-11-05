#include <ui/TextRenderer.h>

#define STB_TRUETYPE_IMPLEMENTATION
#include <stb_truetype.h>

#include <glad/gl.h>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>

TextRenderer::TextRenderer(const char *fontPath, float pixelHeight) {
    lineHeight = pixelHeight;

    //read the whole .ttf file
    std::ifstream file(fontPath, std::ios::binary);
    if (!file)
        throw std::runtime_error(std::string("Failed to open font: ") + fontPath);

    std::vector<unsigned char> fontData((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

    //bake chars into a grayscale atlas
    std::vector<unsigned char> bitmap(ATLAS_SIZE * ATLAS_SIZE);

    int result = stbtt_BakeFontBitmap(
        fontData.data(), 0, pixelHeight,
        bitmap.data(), ATLAS_SIZE, ATLAS_SIZE,
        FIRST_CHAR, NUM_CHARS, chars);
    if (result <= 0)
        throw std::runtime_error("Font atlas too small for this font size");

    //upload texture
    glGenTextures(1, &atlasTexture);
    glBindTexture(GL_TEXTURE_2D, atlasTexture);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // rows are 1 byte per pixel, not 4
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, ATLAS_SIZE, ATLAS_SIZE, 0, GL_RED, GL_UNSIGNED_BYTE, bitmap.data());
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4); // erga3 le 4

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    //we want sampling to return (1, 1, 1, coverage)
    GLint helper[] = {GL_ONE, GL_ONE, GL_ONE, GL_RED};
    glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, helper);

    glBindTexture(GL_TEXTURE_2D, 0);
}

void TextRenderer::draw(RectangleRenderer &renderer, const char* text, float x, float y, const glm::vec4 &color){
    float penX = x;
    float penY = 0.0f; // stb's y grows DOWNWARD

    for (const char *p = text; *p; ++p){
        if (*p == '\n'){
            penX = x;
            penY += lineHeight;
            continue;
        }

        int c = (unsigned char)*p;
        if (c < FIRST_CHAR || c >= FIRST_CHAR + NUM_CHARS) //mesh taba3na
            continue;

        // fills q with the glyph's rect (y-down) + its uvs, and advances penX
        stbtt_aligned_quad q;
        stbtt_GetBakedQuad(chars, ATLAS_SIZE, ATLAS_SIZE, c - FIRST_CHAR, &penX, &penY, &q, 1);

        float w = q.x1 - q.x0;
        float h = q.y1 - q.y0;
        if (w == 0 || h == 0)
            continue;

        // flip the y bc. q.y1 is bottom of glyph but we made it so that y=0 is bottom not top
        float bottom = y - q.y1;
        renderer.draw(q.x0, bottom, w, h, atlasTexture, color, glm::vec4(q.s0, q.t1, q.s1 - q.s0, q.t0 - q.t1));
    }
}

float TextRenderer::measureWidth(const char *text) const {
    float width = 0.0f;
    for (const char *p = text; *p; ++p){
        int c = (unsigned char)*p;
        if (c >= FIRST_CHAR && c < FIRST_CHAR + NUM_CHARS)
            width += chars[c - FIRST_CHAR].xadvance;
    }
    return width;
}

void TextRenderer::exterminate() {
    glDeleteTextures(1, &atlasTexture);
}