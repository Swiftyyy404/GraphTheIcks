#include <glad/gl.h>
#include <ui/render/CutsceneRenderer.h>
#include <ui/Animation.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace {

constexpr float PI = 3.14159265f;

// ---------------------------------------------------------------- staging (screen px, positions are feet)
const glm::vec2 DOOR = {217, 150};
const glm::vec2 FINN_HOME = {450, 300};
const glm::vec2 FINN_FORWARD = {650, 300};
const glm::vec2 ICE_KING_START = {2080, 790};
const glm::vec2 ICE_KING_LAND = {1180, 300};
const glm::vec2 GUNTER_START = {2000, 330};
const glm::vec2 GUNTER_SPOT = {1370, 330};
const glm::vec2 CAVE = {1700, 235};
const glm::vec2 BOLT_TARGET = {FINN_FORWARD.x + 55, FINN_FORWARD.y};
const glm::vec2 ICE_KING_HAND = {-116, 87}; // relative to his feet, in ICE_KING_ATTACK frame 2
const glm::vec2 ICE_KING_HEAD = {-10, 175};

const float FINN_HEIGHT = 120;
const float ICE_KING_HEIGHT = 170;
const float PENGUIN_HEIGHT = 70;
const float LANE_PENGUIN_HEIGHT = 60;
const float BOLT_HEIGHT = 45;
const float BOLT_HIT_HEIGHT = 150;

const float TOP_BAR = 50;
const float BOTTOM_BAR = 130;
const float JUMP_TIME = 0.8f;

const float BOLT_FIRE = 12.4f;
const float BOLT_IMPACT = 12.75f;

const glm::vec4 WHITE(1.0f);

// ---------------------------------------------------------------- subtitles
struct Line {
    float start, end;
    const char *speaker;
    glm::vec4 color;
    const char *text;
};

const glm::vec4 FINN_BLUE(0.45f, 0.82f, 1.0f, 1.0f);
const glm::vec4 ICE_KING_GOLD(1.0f, 0.82f, 0.25f, 1.0f);
const glm::vec4 PENGUIN_GREY(0.80f, 0.85f, 1.0f, 1.0f);

const Line LINES[] = {
    {0.5f, 2.95f, "FINN", FINN_BLUE, "Ahh, another perfect day at the treehouse!"},
    {3.2f, 5.95f, "ICE KING", ICE_KING_GOLD, "Ho ho! Good morning, Finn! I'm here to take your treehouse!"},
    {6.0f, 8.95f, "ICE KING", ICE_KING_GOLD, "Princesses visit you ALL the time. If I live there... they'll visit ME!"},
    {9.0f, 11.95f, "FINN", FINN_BLUE, "No way, man! That treehouse is our home!"},
    {12.0f, 14.15f, "ICE KING", ICE_KING_GOLD, "Then I'll take it by force! Penguins... let the frosty battle BEGIN!"},
    {14.2f, 15.0f, "PENGUIN", PENGUIN_GREY, "Wenk."},
    {15.1f, CUTSCENE_HANDOFF, "FINN", FINN_BLUE, "Algebraic! Defend the treehouse!"},
};
const float TYPE_SPEED = 45.0f; // characters per second
const float SUBTITLE_MAX_WIDTH = 1500.0f;

// ---------------------------------------------------------------- math helpers
float clamp01(float x) { return std::clamp(x, 0.0f, 1.0f); }
float progress(float t, float a, float b) { return clamp01((t - a) / (b - a)); }
float smooth(float t, float a, float b) {
    const float p = progress(t, a, b);
    return p * p * (3 - 2 * p);
}
float ease_out_cubic(float p) { return 1 - std::pow(1 - p, 3.0f); }
float ease_in_out_sine(float p) { return 0.5f - 0.5f * std::cos(PI * p); }
float ease_out_back(float p) {
    const float c1 = 1.70158f, c3 = c1 + 1;
    return 1 + c3 * std::pow(p - 1, 3.0f) + c1 * std::pow(p - 1, 2.0f);
}
float bump(float t, float a, float b) { // 0 -> 1 -> 0 across [a, b]
    if (t < a || t > b) return 0;
    return std::sin(PI * (t - a) / (b - a));
}
glm::vec2 lerp(glm::vec2 a, glm::vec2 b, float p) { return a + (b - a) * p; }
float wrap(float v, float lo, float hi) {
    float r = std::fmod(v - lo, hi - lo);
    if (r < 0) r += hi - lo;
    return lo + r;
}
float hash01(int i, int salt) { // deterministic "random" so the cutscene only depends on time
    unsigned int h = static_cast<unsigned int>(i) * 374761393u + static_cast<unsigned int>(salt) * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return (h & 0xFFFFFF) / static_cast<float>(0xFFFFFF);
}

float cold(float t) { return smooth(t, 3.0f, 4.2f); }

// background.png pixel -> screen (the background is stretched to the whole screen)
float bg_x(float px) { return px * LANE_SCALE_X; }
float bg_y(float py_from_top) { return (910.0f - py_from_top) * LANE_SCALE_Y; }

// ---------------------------------------------------------------- sprites
void load(CutsceneSprite &s, const char *path, int frames, float ref_height, float anchor_x, float ground_y) {
    s.sheet.load(path, frames);
    s.ref_height = ref_height;
    s.anchor_x = anchor_x;
    s.ground_y = ground_y;
}

struct DrawCmd {
    const CutsceneSprite *sprite;
    int frame;
    glm::vec2 feet;
    float height;
    glm::vec4 tint = WHITE;
    glm::vec2 stretch = {1, 1};
};

void draw_sprite(RectangleRenderer &rr, const DrawCmd &c) {
    const CutsceneSprite &s = *c.sprite;
    const float scale = c.height / s.ref_height;
    const float sx = scale * c.stretch.x, sy = scale * c.stretch.y;
    const float frame_w = static_cast<float>(s.sheet.width) / s.sheet.frameCount;
    rr.draw(c.feet.x - s.anchor_x * sx, c.feet.y - s.ground_y * sy,
            frame_w * sx, s.sheet.height * sy,
            s.sheet.texture, c.tint, s.sheet.frameUV(c.frame));
}

// ---------------------------------------------------------------- where the Ice King is
glm::vec2 ice_king_feet(float t) {
    if (t < 3.2f) return ICE_KING_START;
    if (t < 5.2f) {
        const float p = progress(t, 3.2f, 5.2f);
        return {
            ICE_KING_START.x + (ICE_KING_LAND.x - ICE_KING_START.x) * ease_out_cubic(p),
            ICE_KING_START.y + (ICE_KING_LAND.y - ICE_KING_START.y) * ease_in_out_sine(p) + 12 * std::sin(t * 9) * (1 - p),
        };
    }
    const float hover = 4 * std::sin(t * 2.6f) * smooth(t, 5.4f, 6.0f);
    const float lift = 35 * smooth(t, 6.0f, 6.6f) * (1 - smooth(t, 8.7f, 9.3f)); // floats while he daydreams
    return {ICE_KING_LAND.x, ICE_KING_LAND.y + hover + lift};
}

} // namespace

CutsceneRenderer::CutsceneRenderer() {
    try {
        background_texture = load_texture("sprites/cutscene/BACKGROUND_EMPTY_SKY.png");
        cloud_textures[0] = load_texture("sprites/cutscene/CLOUD_1.png");
        cloud_textures[1] = load_texture("sprites/cutscene/CLOUD_2.png");
        flag_texture = load_texture("sprites/cutscene/FLAG.png");

        // anchors / ground lines measured from the sheets (source pixels, bottom-left origin)
        load(finn_jump, "sprites/fin/FIN_JUMPING.png", 8, 294, 157, 138);
        load(finn_attack, "sprites/fin/FIN_ATTACKING.png", 7, 86, 70, 0);
        load(ice_king_fly, "sprites/ice-king/ICE_KING_WALKING.png", 6, 335, 186, 182);
        load(ice_king_attack, "sprites/ice-king/ICE_KING_ATTACK.png", 4, 383, 285, 134);
        load(penguin_walk, "sprites/gunter/GUNTER_WALKING.png", 8, 294, 130, 200);
        load(ice_bolt, "sprites/projectile/SNOW.png", 2, 380, 135, 331);           // anchor = tip
        load(ice_bolt_hit, "sprites/projectile/SNOW_EXPLOSION.png", 2, 506, 640, 360); // anchor = center
    } catch (...) {
        exterminate();
        throw;
    }
}

void CutsceneRenderer::draw_sky(RectangleRenderer &rr, float t) {
    const float c = cold(t);

    rr.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, background_texture);

    // clouds drift left and wrap around
    struct Cloud { float x, top, w, h, speed; };
    const Cloud clouds[2] = {
        {386, 20, 257, 79, 14},
        {1255, 50, 163, 53, 22},
    };
    for (int i = 0; i < 2; ++i) {
        const Cloud &cl = clouds[i];
        const float w = bg_x(cl.w), h = cl.h * LANE_SCALE_Y;
        const float x = wrap(bg_x(cl.x) - cl.speed * t, -w, SCREEN_WIDTH);
        rr.draw(x, bg_y(cl.top + cl.h), w, h, cloud_textures[i]);
    }

    // flag waves: drawn as thin vertical strips, the further from the pole the more it moves
    const int STRIPS = 12;
    const float fx = bg_x(213), fy = bg_y(385), fw = bg_x(60), fh = 37 * LANE_SCALE_Y;
    for (int i = 0; i < STRIPS; ++i) {
        const float k = static_cast<float>(i) / (STRIPS - 1);
        const float amp = (2.5f + 3.5f * c) * k;
        const float offset = amp * std::sin(t * (5.0f + 3.0f * c) - i * 0.8f);
        rr.draw(fx + i * fw / STRIPS, fy + offset, fw / STRIPS + 0.5f, fh, flag_texture, WHITE,
                glm::vec4(static_cast<float>(i) / STRIPS, 0.0f, 1.0f / STRIPS, 1.0f));
    }

    // cold tint: whole scene a little blue, sky a lot more
    rr.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(0.35f, 0.55f, 1.0f, 0.16f * c));
    const float horizon = bg_y(388);
    rr.draw(0, horizon, SCREEN_WIDTH, SCREEN_HEIGHT - horizon, 0, glm::vec4(0.22f, 0.32f, 0.65f, 0.25f * c));
}

void CutsceneRenderer::draw_characters(RectangleRenderer &rr, float t) {
    std::vector<DrawCmd> cmds;

    // ------------------------------------------------ Finn
    {
        DrawCmd finn{&finn_jump, 0, FINN_HOME, FINN_HEIGHT};
        const float breathe = 1 + 0.012f * std::sin(t * 3);

        if (t < 0.3f) { // stepping out of the door
            const float a = progress(t, 0, 0.3f);
            finn.feet = DOOR;
            finn.tint.a = a;
            finn.stretch = glm::vec2(0.85f + 0.15f * a);
        } else if (t < 1.1f) { // hop off the porch
            finn.frame = oneshot_frame(t - 0.3f, JUMP_TIME, 8);
            finn.feet = lerp(DOOR, FINN_HOME, ease_in_out_sine(progress(t, 0.3f, 1.1f)));
        } else if (t < 9.0f) { // stretch, then get startled by the Ice King
            const float s = bump(t, 1.4f, 2.6f);
            finn.stretch = {1 - 0.07f * s, (1 + 0.12f * s) * breathe};
            finn.feet.y += 18 * bump(t, 3.4f, 3.7f);
        } else if (t < 9.8f) { // jump forward
            finn.frame = oneshot_frame(t - 9.0f, JUMP_TIME, 8);
            finn.feet = lerp(FINN_HOME, FINN_FORWARD, ease_in_out_sine(progress(t, 9.0f, 9.8f)));
        } else if (t < 12.8f) { // draw the sword and point it
            finn.sprite = &finn_attack;
            finn.frame = oneshot_frame(t - 9.8f, 0.5f, 4);
            finn.feet = FINN_FORWARD;
            finn.stretch.y = breathe;
        } else if (t < 13.6f) { // dodge back from the ice bolt
            finn.frame = oneshot_frame(t - 12.8f, JUMP_TIME, 8);
            finn.feet = lerp(FINN_FORWARD, FINN_HOME, ease_out_cubic(progress(t, 12.8f, 13.6f)));
        } else if (t < 15.0f) {
            finn.stretch.y = breathe;
        } else if (t < 15.8f) { // hop...
            finn.frame = oneshot_frame(t - 15.0f, JUMP_TIME, 8);
        } else { // ...and sword up!
            const float s = bump(t, 15.8f, 16.1f);
            finn.sprite = &finn_attack;
            finn.frame = 1;
            finn.stretch = glm::vec2(1 + 0.08f * s);
            finn.feet.y += 6 * s;
        }
        cmds.push_back(finn);
    }

    // ------------------------------------------------ Ice King
    if (t >= 3.2f) {
        DrawCmd king{&ice_king_fly, looping_frame(t, 10.0f, 6), ice_king_feet(t), ICE_KING_HEIGHT};

        if (t < 5.2f) { // flying in, beard flapping in the wind
            king.stretch.x = 1 + 0.03f * std::sin(t * 30);
        } else if (t < 6.0f) { // landing squash
            const float s = bump(t, 5.2f, 5.55f);
            king.stretch = {1 + 0.10f * s, 1 - 0.12f * s};
            king.frame = looping_frame(t, 6.0f, 6);
        } else if (t < 9.0f) { // wiggly fingers
            king.sprite = &ice_king_attack;
            king.frame = looping_frame(t, 8.0f, 2);
        } else if (t >= 12.0f && t < 13.1f) { // ICE BOLT
            king.sprite = &ice_king_attack;
            king.frame = t < 12.2f ? 0 : t < 12.35f ? 1 : t < 12.75f ? 2 : 3;
        } else {
            king.frame = looping_frame(t, 6.0f, 6);
        }
        king.height = ICE_KING_HEIGHT;
        cmds.push_back(king);
    }

    // ------------------------------------------------ Gunter (the one who says "Wenk.")
    if (t >= 4.0f) {
        DrawCmd gunter{&penguin_walk, 0, GUNTER_SPOT, PENGUIN_HEIGHT};
        if (t < 6.0f) {
            gunter.feet = lerp(GUNTER_START, GUNTER_SPOT, progress(t, 4.0f, 6.0f));
            gunter.frame = looping_frame(t, 12.0f, 8);
        }
        const float wenk = bump(t, 14.2f, 14.5f);
        gunter.feet.y += 22 * wenk;
        gunter.stretch.y = 1 + 0.1f * wenk;
        cmds.push_back(gunter);
    }

    // ------------------------------------------------ penguin army out of the cave
    const int lanes[] = {1, 2, 3, 2, 1, 3};
    for (int i = 0; i < 6; ++i) {
        const float age = t - (12.9f + 0.35f * i);
        if (age < 0) continue;

        const glm::vec2 lane_entry = {CAVE.x - 90, LANE_Y(lanes[i]) + 18};
        DrawCmd p{&penguin_walk, looping_frame(age + i * 0.13f, 12.0f, 8), {}, LANE_PENGUIN_HEIGHT};
        p.feet = lerp(CAVE, lane_entry, ease_in_out_sine(progress(age, 0, 0.7f)));
        p.feet.x -= 85 * std::max(0.0f, age - 0.7f);
        const float light = 0.25f + 0.75f * smooth(age, 0, 0.6f); // coming out of the dark cave
        p.tint = glm::vec4(light, light, light, 1);
        cmds.push_back(p);
    }

    // far (higher on screen) first
    std::stable_sort(cmds.begin(), cmds.end(), [](const DrawCmd &a, const DrawCmd &b) {
        return a.feet.y > b.feet.y;
    });
    for (const DrawCmd &c : cmds)
        draw_sprite(rr, c);
}

void CutsceneRenderer::draw_effects(RectangleRenderer &rr, float t) {
    // ------------------------------------------------ hearts
    static const char *HEART[6] = {
        ".##.##.",
        "#o#####",
        "#######",
        ".#####.",
        "..###..",
        "...#...",
    };
    const glm::vec2 head = ice_king_feet(t) + ICE_KING_HEAD;
    for (int k = 0;; ++k) {
        const float spawn = 6.3f + 0.28f * k;
        if (spawn > 8.6f) break;
        const float life = 1.1f;
        const float age = t - spawn;
        if (age < 0 || age > life) continue;

        const float pop = age < 0.18f ? ease_out_back(age / 0.18f) : 1.0f;
        const float cell = 5.0f * pop;
        const float alpha = 1 - smooth(age, life - 0.4f, life);
        const float x = head.x + (hash01(k, 7) - 0.5f) * 110 - 3.5f * cell;
        const float y = head.y + 10 + 70 * ease_out_cubic(age / life);

        for (int r = 0; r < 6; ++r)
            for (int col = 0; col < 7; ++col) {
                const char ch = HEART[r][col];
                if (ch == '.') continue;
                const glm::vec4 color = ch == 'o' ? glm::vec4(1, 1, 1, alpha) : glm::vec4(1.0f, 0.42f, 0.68f, alpha);
                rr.draw(x + col * cell, y + (5 - r) * cell, cell, cell, 0, color);
            }
    }

    // ------------------------------------------------ ice bolt
    if (t >= BOLT_FIRE && t < BOLT_IMPACT) {
        const glm::vec2 hand = ice_king_feet(BOLT_FIRE) + ICE_KING_HAND;
        const float p = progress(t, BOLT_FIRE, BOLT_IMPACT);
        DrawCmd bolt{&ice_bolt, looping_frame(t, 12.0f, 2), lerp(hand, BOLT_TARGET, p), BOLT_HEIGHT};
        bolt.feet.y += 30 * std::sin(PI * p);
        draw_sprite(rr, bolt);
    }
    if (t >= BOLT_IMPACT && t < BOLT_IMPACT + 0.45f) {
        const float age = t - BOLT_IMPACT;
        DrawCmd hit{&ice_bolt_hit, age < 0.2f ? 0 : 1, BOLT_TARGET + glm::vec2(0, 25), BOLT_HIT_HEIGHT};
        hit.tint.a = 1 - smooth(age, 0.3f, 0.45f);
        draw_sprite(rr, hit);
    }

    // ------------------------------------------------ snow (starts with the cold, ramps up)
    if (t >= 3.0f) {
        for (int i = 0; i < 180; ++i) {
            const float start = 3.0f + hash01(i, 1) * 2.5f;
            if (t < start) continue;
            const float speed = 70 + 90 * hash01(i, 2);
            const float size = 3 + std::floor(hash01(i, 3) * 3) * 2;
            const float fall = speed * (t - start);
            const float y = SCREEN_HEIGHT + 10 - std::fmod(fall, SCREEN_HEIGHT + 20.0f);
            const float x = wrap(hash01(i, 4) * SCREEN_WIDTH - fall * 0.25f + 15 * std::sin(t * 1.5f + i),
                                 -20, SCREEN_WIDTH + 20);
            rr.draw(x, y, size, size, 0, glm::vec4(1, 1, 1, 0.85f * smooth(t, start, start + 0.3f)));
        }
    }
}

void CutsceneRenderer::draw_subtitles(RectangleRenderer &rr, float t) {
    for (const Line &line : LINES) {
        if (t < line.start || t >= line.end) continue;

        const float alpha = smooth(t, line.start, line.start + 0.15f) * (1 - smooth(t, line.end - 0.15f, line.end));
        const std::string prefix = std::string(line.speaker) + ": ";
        const float prefix_w = text_bold.measureWidth(prefix.c_str());

        // word wrap (first row also holds the speaker's name)
        std::vector<std::string> rows(1);
        std::string word;
        const std::string text = std::string(line.text) + " ";
        for (char ch : text) {
            if (ch != ' ') { word += ch; continue; }
            const std::string attempt = rows.back().empty() ? word : rows.back() + " " + word;
            const float limit = SUBTITLE_MAX_WIDTH - (rows.size() == 1 ? prefix_w : 0);
            if (!rows.back().empty() && text_regular.measureWidth(attempt.c_str()) > limit)
                rows.push_back(word);
            else
                rows.back() = attempt;
            word.clear();
        }

        // typewriter
        int budget = static_cast<int>((t - line.start) * TYPE_SPEED);
        const float row_gap = 46;
        float y = rows.size() == 1 ? 52 : 52 + row_gap * 0.5f * (rows.size() - 1);
        for (std::size_t r = 0; r < rows.size(); ++r) {
            const float extra = r == 0 ? prefix_w : 0;
            const float full_w = extra + text_regular.measureWidth(rows[r].c_str());
            float x = (SCREEN_WIDTH - full_w) / 2;

            if (r == 0) {
                glm::vec4 name_color = line.color;
                name_color.a = alpha;
                text_bold.draw(rr, prefix.c_str(), x, y, name_color);
                x += prefix_w;
            }
            const int shown = std::clamp(budget, 0, static_cast<int>(rows[r].size()));
            budget -= shown + 1;
            text_regular.draw(rr, rows[r].substr(0, shown).c_str(), x, y, glm::vec4(1, 1, 1, alpha));
            y -= row_gap;
        }
    }
}

void CutsceneRenderer::render(RectangleRenderer &rr, float t) {
    // screen shake when the ice bolt lands (shift the whole viewport, UI stays still)
    GLint vp[4];
    glGetIntegerv(GL_VIEWPORT, vp);
    const float shake = 1 - progress(t, BOLT_IMPACT, BOLT_IMPACT + 0.35f);
    if (t >= BOLT_IMPACT && shake > 0) {
        const int dx = static_cast<int>(10 * shake * std::sin(t * 90));
        const int dy = static_cast<int>(7 * shake * std::cos(t * 75));
        glViewport(vp[0] + dx, vp[1] + dy, vp[2], vp[3]);
    }

    draw_sky(rr, t);
    draw_characters(rr, t);
    draw_effects(rr, t);

    glViewport(vp[0], vp[1], vp[2], vp[3]);

    // letterbox bars slide in
    const float bars = ease_out_cubic(progress(t, 0, 0.6f));
    const glm::vec4 black(0, 0, 0, 1);
    rr.draw(0, SCREEN_HEIGHT - TOP_BAR * bars, SCREEN_WIDTH, TOP_BAR * bars, 0, black);
    rr.draw(0, 0, SCREEN_WIDTH, BOTTOM_BAR * bars, 0, black);

    draw_subtitles(rr, t);

    // fade in from black, fade out to white
    rr.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(0, 0, 0, 1 - smooth(t, 0, 0.7f)));
    rr.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(1, 1, 1, smooth(t, 16.0f, CUTSCENE_HANDOFF)));
}

void CutsceneRenderer::render_handoff(RectangleRenderer &rr, float t) {
    const float white = 1 - smooth(t, CUTSCENE_HANDOFF, CUTSCENE_END - 0.2f);
    if (white > 0)
        rr.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(1, 1, 1, white));
}

float CutsceneRenderer::card_slide_offset(float t) {
    if (t >= CUTSCENE_END) return 0;
    const float p = progress(t, CUTSCENE_HANDOFF + 0.1f, CUTSCENE_END - 0.1f);
    return (1 - ease_out_back(p)) * (SCREEN_HEIGHT - CARD_Y + 20);
}

void CutsceneRenderer::exterminate() {
    glDeleteTextures(1, &background_texture);
    glDeleteTextures(2, cloud_textures);
    glDeleteTextures(1, &flag_texture);
    background_texture = flag_texture = 0;
    cloud_textures[0] = cloud_textures[1] = 0;

    for (CutsceneSprite *s : {&finn_jump, &finn_attack, &ice_king_fly, &ice_king_attack,
                              &penguin_walk, &ice_bolt, &ice_bolt_hit})
        s->sheet.exterminate();

    text_regular.exterminate();
    text_bold.exterminate();
}
