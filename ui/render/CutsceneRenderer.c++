#include <glad/gl.h>
#include <ui/render/CutsceneRenderer.h>
#include <ui/Animation.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#define PI 3.14159265f

// positions is where the feet go:
static const glm::vec2 DOOR = {217, 150};
static const glm::vec2 FINN_HOME = {450, 300};
static const glm::vec2 FINN_FORWARD = {650, 300};
static const glm::vec2 ICE_KING_START = {2080, 790};
static const glm::vec2 ICE_KING_LAND = {1180, 300};
static const glm::vec2 GUNTER_START = {2000, 330};
static const glm::vec2 GUNTER_SPOT = {1370, 330};
static const glm::vec2 CAVE = {1565 * LANE_SCALE_X, (910 - 755) * LANE_SCALE_Y};
static const glm::vec2 BOLT_TARGET = {FINN_FORWARD.x, FINN_FORWARD.y + 35};
// Hand in frame 2, measured from the top-left of its 512 x 460 cell.
static const glm::vec2 ICE_KING_HAND_PIXEL = {90, 220};
static const glm::vec2 ICE_KING_HEAD = {-10, 175};

static const float FINN_HEIGHT = 120;
static const float ICE_KING_HEIGHT = 170;
static const float PENGUIN_HEIGHT = 70;
static const float LANE_PENGUIN_HEIGHT = 60;
static const float BOLT_HEIGHT = 45;
static const float BOLT_HIT_HEIGHT = 150;

static const float TOP_BAR = 50;
static const float BOTTOM_BAR = 130;
static const float JUMP_TIME = JUMP_DURATION;

static const float CAST_START = 12.0f;
static const float BOLT_FIRE = 12.4f;
static const float BOLT_IMPACT = 12.85f;
static const float DODGE_START = BOLT_FIRE + 0.05f;
static const float DODGE_END = DODGE_START + JUMP_TIME;
static const float CAST_END = BOLT_IMPACT + 0.35f;
static const float PENGUINS_START = 13.6f;
static const float RALLY_START = 15.1f;

// color of text
static const glm::vec4 WHITE(1.0f);
static const glm::vec4 FINN_BLUE(0.45f, 0.82f, 1.0f, 1.0f);
static const glm::vec4 ICE_KING_GOLD(1.0f, 0.82f, 0.25f, 1.0f);
static const glm::vec4 PENGUIN_GREY(0.80f, 0.85f, 1.0f, 1.0f);

// 1 liner dialog
struct Line {
    float start;
    float end;
    const char *speaker;
    glm::vec4 color;
    const char *text;
};

static const Line LINES[] = {
    {0.5f, 2.95f, "FINN", FINN_BLUE, "Ahh, another perfect day at the treehouse!"},
    {3.2f, 5.95f, "ICE KING", ICE_KING_GOLD, "Ho ho! Good morning, Finn! I'm here to take your treehouse!"},
    {6.0f, 8.95f, "ICE KING", ICE_KING_GOLD, "Princesses visit you ALL the time. If I live there... they'll visit ME!"},
    {9.0f, 11.95f, "FINN", FINN_BLUE, "No way, man! That treehouse is our home!"},
    {12.0f, 14.15f, "ICE KING", ICE_KING_GOLD, "Then I'll take it by force! Penguins... let the frosty battle BEGIN!"},
    {14.2f, 15.0f, "PENGUIN", PENGUIN_GREY, "Wenk."},
    {15.1f, CUTSCENE_HANDOFF, "FINN", FINN_BLUE, "Algebraic! Defend the treehouse!"},
};

static const float TYPE_SPEED = 45.0f; // letters per second
static const float SUBTITLE_MAX_WIDTH = 1500.0f;


// gives you percentage of progress happened between range (a,b)
static float progress(float t, float a, float b) {
    return std::clamp((t - a) / (b - a), 0.0f, 1.0f);
}

// progress but starts and ends slowly not in constant speed
static float smooth(float t, float a, float b) {
    float p = progress(t, a, b);
    return p * p * (3 - 2 * p);
}

// start fast and end slower
static float ease_out_cubic(float p) {
    return 1 - std::pow(1 - p, 3.0f);
}

// slow at start, fast at mid, slow at end
static float ease_in_out_sine(float p) {
    return 0.5f - 0.5f * std::cos(PI * p);
}

// overshoots a bit then settle back (boing effect lmao)
static float ease_out_back(float p) {
    float c1 = 1.70158f;
    float c3 = c1 + 1;
    return 1 + c3 * std::pow(p - 1, 3.0f) + c1 * std::pow(p - 1, 2.0f);
}

// goes 0 to 1 to 0 between (a, b)
static float bump(float t, float a, float b) {
    if (t < a || t > b)
        return 0;
    return std::sin(PI * (t - a) / (b - a));
}

// gets point p% from a and b
static glm::vec2 lerp(glm::vec2 a, glm::vec2 b, float p) {
    return a + (b - a) * p;
}

static glm::vec2 jump_feet(glm::vec2 from, glm::vec2 to, float age) {
    float p = progress(age, 0, JUMP_TIME);
    glm::vec2 feet = lerp(from, to, ease_in_out_sine(p));
    feet.y += 65 * std::sin(PI * p);
    return feet;
}

// keeps v inside (lo, hi) by wrapping around
static float wrap(float v, float lo, float hi) {
    float r = std::fmod(v - lo, hi - lo);
    if (r < 0)
        r += hi - lo;
    return lo + r;
}

// A random number generator thats deterministic, so output is always same for some input
static float hash01(int i, int salt) {
    unsigned int h = (unsigned int)i * 374761393u + (unsigned int)salt * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return (h & 0xFFFFFF) / (float)0xFFFFFF;
}

// how cold the scene is
static float cold(float t) {
    return smooth(t, 3.0f, 4.2f);
}

// background.png pixel to screen pixel
static float bg_x(float px) {
    return px * LANE_SCALE_X;
}

// background.png pixel to screen pixel (y is from top)
static float bg_y(float py) {
    return (910.0f - py) * LANE_SCALE_Y;
}

static void load(CutsceneSprite &s, const char *path, int frames, float ref_height, float anchor_x, float ground_y) {
    s.sheet.load(path, frames);
    s.ref_height = ref_height;
    s.anchor_x = anchor_x;
    s.ground_y = ground_y;
}

// one sprite to draw this frame
struct Actor {
    const CutsceneSprite *sprite;
    int frame;
    glm::vec2 feet;
    float height;
    glm::vec4 tint = WHITE;
    glm::vec2 stretch = {1, 1};
};

static void draw_actor(RectangleRenderer &rr, const Actor &a) {
    const CutsceneSprite &s = *a.sprite;
    float scale = a.height / s.ref_height;
    float sx = scale * a.stretch.x;
    float sy = scale * a.stretch.y;
    float frame_width = (float)s.sheet.width / s.sheet.frameCount;

    float x = a.feet.x - s.anchor_x * sx;
    float y = a.feet.y - s.ground_y * sy;
    rr.draw(x, y, frame_width * sx, s.sheet.height * sy, s.sheet.texture, a.tint, s.sheet.frameUV(a.frame));
}

// higher on screen = further away = drawn first
static bool further_away(const Actor &a, const Actor &b) {
    return a.feet.y > b.feet.y;
}

static glm::vec2 ice_king_feet(float t) {
    if (t < 3.2f)
        return ICE_KING_START;

    // flying in
    if (t < 5.2f) {
        float p = progress(t, 3.2f, 5.2f);
        float x = ICE_KING_START.x + (ICE_KING_LAND.x - ICE_KING_START.x) * ease_out_cubic(p);
        float y = ICE_KING_START.y + (ICE_KING_LAND.y - ICE_KING_START.y) * ease_in_out_sine(p) + 12 * std::sin(t * 9) * (1 - p);
        return {x, y};
    }

    float hover = 4 * std::sin(t * 2.6f) * smooth(t, 5.4f, 6.0f);
    float lift = 35 * smooth(t, 6.0f, 6.6f) * (1 - smooth(t, 8.7f, 9.3f)); // floats up while talking about princesses
    return {ICE_KING_LAND.x, ICE_KING_LAND.y + hover + lift};
}


CutsceneRenderer::CutsceneRenderer() {
    try {
        background_texture = load_texture("sprites/cutscene/BACKGROUND_EMPTY_SKY.png");
        cloud_textures[0] = load_texture("sprites/cutscene/CLOUD_1.png");
        cloud_textures[1] = load_texture("sprites/cutscene/CLOUD_2.png");
        flag_texture = load_texture("sprites/cutscene/FLAG.png");

        // numbers are in pixels of the png: (frames, height of the character, x of the character, y of the feet)
        // Visible body heights and feet anchors, not the padded cell dimensions.
        // Finn's attack height excludes the raised sword so his body keeps its size.
        load(finn_jump, "sprites/fin/FIN_JUMPING.png", 8, 505, 320, 42);
        load(finn_attack, "sprites/fin/FIN_ATTACKING.png", 7, 86, 100, 38);
        load(ice_king_fly, "sprites/ice-king/ICE_KING_WALKING.png", 6, 88, 110, 42);
        load(ice_king_attack, "sprites/ice-king/ICE_KING_ATTACK.png", 4, 355, 250, 46);
        load(penguin_walk, "sprites/gunter/GUNTER_WALKING.png", 8, 326, 135, 198);
        load(ice_bolt, "sprites/projectile/SNOW.png", 2, 678, 21, 340);              // tip
        load(ice_bolt_hit, "sprites/projectile/SNOW_EXPLOSION.png", 2, 664, 550, 355); // centre
    } catch (...) {
        exterminate();
        throw;
    }
}

void CutsceneRenderer::draw_sky(RectangleRenderer &rr, float t) {
    float c = cold(t);

    rr.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, background_texture);

    // clouds (x, top, width, height, speed)
    float clouds[2][5] = {
        {386, 20, 257, 79, 14},
        {1255, 50, 163, 53, 22},
    };
    for (int i = 0; i < 2; i++) {
        float w = bg_x(clouds[i][2]);
        float h = clouds[i][3] * LANE_SCALE_Y;
        float x = wrap(bg_x(clouds[i][0]) - clouds[i][4] * t, -w, SCREEN_WIDTH);
        float y = bg_y(clouds[i][1] + clouds[i][3]);
        rr.draw(x, y, w, h, cloud_textures[i]);
    }

    // flag is cut into 12 thin strips, each one moves up/down a bit more than the one before it
    int strips = 12;
    float flag_x = bg_x(213);
    float flag_y = bg_y(385);
    float flag_w = bg_x(60);
    float flag_h = 37 * LANE_SCALE_Y;
    for (int i = 0; i < strips; i++) {
        float k = (float)i / (strips - 1);
        float amp = (2.5f + 3.5f * c) * k;
        float offset = amp * std::sin(t * (5.0f + 3.0f * c) - i * 0.8f);
        glm::vec4 uv((float)i / strips, 0.0f, 1.0f / strips, 1.0f);
        rr.draw(flag_x + i * flag_w / strips, flag_y + offset, flag_w / strips + 0.5f, flag_h, flag_texture, WHITE, uv);
    }

    // blue tint on everything + more on the sky
    rr.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(0.35f, 0.55f, 1.0f, 0.16f * c));
    float horizon = bg_y(388);
    rr.draw(0, horizon, SCREEN_WIDTH, SCREEN_HEIGHT - horizon, 0, glm::vec4(0.22f, 0.32f, 0.65f, 0.25f * c));
}

void CutsceneRenderer::draw_characters(RectangleRenderer &rr, float t) {
    std::vector<Actor> actors;

    // finn
    Actor finn{&finn_jump, 0, FINN_HOME, FINN_HEIGHT};
    float breathe = 1 + 0.012f * std::sin(t * 3);

    if (t < 0.3f) {
        // coming out of the door
        float a = progress(t, 0, 0.3f);
        finn.feet = DOOR;
        finn.tint.a = a;
        finn.stretch = glm::vec2(0.85f + 0.15f * a);
    }
    else if (t < 1.1f) {
        // hops down
        finn.frame = oneshot_frame(t - 0.3f, JUMP_TIME, 8);
        finn.feet = jump_feet(DOOR, FINN_HOME, t - 0.3f);
    }
    else if (t < 9.0f) {
        // stretches, then jumps a little when the ice king shows up
        float s = bump(t, 1.4f, 2.6f);
        finn.stretch = {1 - 0.07f * s, (1 + 0.12f * s) * breathe};
        finn.feet.y += 18 * bump(t, 3.4f, 3.7f);
    }
    else if (t < 9.8f) {
        // jumps forward
        finn.frame = oneshot_frame(t - 9.0f, JUMP_TIME, 8);
        finn.feet = jump_feet(FINN_HOME, FINN_FORWARD, t - 9.0f);
    }
    else if (t < DODGE_START) {
        // sword out
        finn.sprite = &finn_attack;
        // Draw the sword, then hold it ready instead of freezing mid-slash.
        finn.frame = oneshot_frame(t - 9.8f, ATTACK_ANIM_DURATION, finn_attack.sheet.frameCount);
        finn.feet = FINN_FORWARD;
        finn.stretch.y = breathe;
    }
    else if (t < DODGE_END) {
        // jumps back from the ice bolt
        finn.frame = oneshot_frame(t - DODGE_START, JUMP_TIME, finn_jump.sheet.frameCount);
        finn.feet = jump_feet(FINN_FORWARD, FINN_HOME, t - DODGE_START);
    }
    else if (t < RALLY_START) {
        finn.stretch.y = breathe;
    }
    else if (t < RALLY_START + JUMP_TIME) {
        finn.frame = oneshot_frame(t - RALLY_START, JUMP_TIME, finn_jump.sheet.frameCount);
        finn.feet = jump_feet(FINN_HOME, FINN_HOME, t - RALLY_START);
    }
    else {
        // sword up (the fist pump)
        float s = bump(t, RALLY_START + JUMP_TIME, RALLY_START + JUMP_TIME + 0.3f);
        finn.sprite = &finn_attack;
        finn.frame = 1;
        finn.stretch = glm::vec2(1 + 0.08f * s);
        finn.feet.y += 6 * s;
    }
    actors.push_back(finn);

    // ice king
    if (t >= 3.2f) {
        Actor king{&ice_king_fly, looping_frame(t, 10.0f, 6), ice_king_feet(t), ICE_KING_HEIGHT};

        if (t < 5.2f) {
            // beard flapping while flying
            king.stretch.x = 1 + 0.03f * std::sin(t * 30);
        }
        else if (t < 6.0f) {
            // squash when he lands
            float s = bump(t, 5.2f, 5.55f);
            king.stretch = {1 + 0.10f * s, 1 - 0.12f * s};
            king.frame = looping_frame(t, 6.0f, 6);
        }
        else if (t < 9.0f) {
            // Stay in the flying pose while talking; reserve casting for the threat.
            king.frame = looping_frame(t, 6.0f, ice_king_fly.sheet.frameCount);
        }
        else if (t >= CAST_START && t < CAST_END) {
            // shooting the ice bolt
            king.sprite = &ice_king_attack;
            if (t < CAST_START + 0.2f)
                king.frame = 0;
            else if (t < BOLT_FIRE)
                king.frame = 1;
            else if (t < BOLT_IMPACT)
                king.frame = 2;
            else
                king.frame = 3;
        }
        else {
            king.frame = looping_frame(t, 6.0f, 6);
        }
        king.height = ICE_KING_HEIGHT;
        actors.push_back(king);
    }

    // gunter
    if (t >= 4.0f) {
        Actor gunter{&penguin_walk, 0, GUNTER_SPOT, PENGUIN_HEIGHT};
        if (t < 6.0f) {
            gunter.feet = lerp(GUNTER_START, GUNTER_SPOT, progress(t, 4.0f, 6.0f));
            gunter.frame = looping_frame(t, 12.0f, 8);
        }
        float wenk = bump(t, 14.2f, 14.5f);
        gunter.feet.y += 22 * wenk;
        gunter.stretch.y = 1 + 0.1f * wenk;
        actors.push_back(gunter);
    }

    // penguins coming out of the cave into the lanes
    int lanes[6] = {1, 2, 3, 2, 1, 3};
    for (int i = 0; i < 6; i++) {
        float age = t - (PENGUINS_START + 0.35f * i);
        if (age < 0)
            continue;

        glm::vec2 lane_start = {_LANES_X[lanes[i]] + _LANE_WIDTH[lanes[i]] - 30,
                               LANE_Y(lanes[i]) + 18};
        Actor p{&penguin_walk, looping_frame(age + i * 0.13f, 12.0f, 8), {}, LANE_PENGUIN_HEIGHT};
        p.feet = lerp(CAVE, lane_start, ease_in_out_sine(progress(age, 0, 0.7f)));
        p.feet.x -= 85 * std::max(0.0f, age - 0.7f);

        // dark at first since they're coming out of the cave
        float light = 0.25f + 0.75f * smooth(age, 0, 0.6f);
        p.tint = glm::vec4(light, light, light, 1);
        actors.push_back(p);
    }

    std::stable_sort(actors.begin(), actors.end(), further_away);
    for (const Actor &a : actors)
        draw_actor(rr, a);
}

void CutsceneRenderer::draw_effects(RectangleRenderer &rr, float t) {
    // hearts above the ice king ('o' is the white shine)
    static const char *HEART[6] = {
        ".##.##.",
        "#o#####",
        "#######",
        ".#####.",
        "..###..",
        "...#...",
    };
    glm::vec2 head = ice_king_feet(t) + ICE_KING_HEAD;
    float life = 1.1f;

    for (int k = 0; 6.3f + 0.28f * k <= 8.6f; k++) {
        float age = t - (6.3f + 0.28f * k);
        if (age < 0 || age > life)
            continue;

        float pop = 1.0f;
        if (age < 0.18f)
            pop = ease_out_back(age / 0.18f);

        float cell = 5.0f * pop;
        float alpha = 1 - smooth(age, life - 0.4f, life);
        float x = head.x + (hash01(k, 7) - 0.5f) * 110 - 3.5f * cell;
        float y = head.y + 10 + 70 * ease_out_cubic(age / life);

        glm::vec4 pink(1.0f, 0.42f, 0.68f, alpha);
        glm::vec4 shine(1, 1, 1, alpha);
        for (int r = 0; r < 6; r++) {
            for (int col = 0; col < 7; col++) {
                if (HEART[r][col] == '.')
                    continue;
                glm::vec4 color = HEART[r][col] == 'o' ? shine : pink;
                rr.draw(x + col * cell, y + (5 - r) * cell, cell, cell, 0, color);
            }
        }
    }

    // ice bolt flying
    if (t >= BOLT_FIRE && t < BOLT_IMPACT) {
        float scale = ICE_KING_HEIGHT / ice_king_attack.ref_height;
        glm::vec2 hand = ice_king_feet(BOLT_FIRE) + scale * glm::vec2(
            ICE_KING_HAND_PIXEL.x - ice_king_attack.anchor_x,
            ice_king_attack.sheet.height - ICE_KING_HAND_PIXEL.y - ice_king_attack.ground_y);
        float p = progress(t, BOLT_FIRE, BOLT_IMPACT);
        Actor bolt{&ice_bolt, looping_frame(t, 12.0f, 2), lerp(hand, BOLT_TARGET, p), BOLT_HEIGHT};
        bolt.feet.y += 30 * std::sin(PI * p);
        draw_actor(rr, bolt);
    }

    // ice bolt hitting the ground
    if (t >= BOLT_IMPACT && t < BOLT_IMPACT + 0.45f) {
        float age = t - BOLT_IMPACT;
        int frame = age < 0.2f ? 0 : 1;
        Actor hit{&ice_bolt_hit, frame, BOLT_TARGET, BOLT_HIT_HEIGHT};
        hit.tint.a = 1 - smooth(age, 0.3f, 0.45f);
        draw_actor(rr, hit);
    }

    // snow, every flake starts at a different time so it gets heavier slowly
    if (t >= 3.0f) {
        for (int i = 0; i < 180; i++) {
            float start = 3.0f + hash01(i, 1) * 2.5f;
            if (t < start)
                continue;

            float speed = 70 + 90 * hash01(i, 2);
            float size = 3 + std::floor(hash01(i, 3) * 3) * 2; // 3, 5 or 7
            float fall = speed * (t - start);
            float y = SCREEN_HEIGHT + 10 - std::fmod(fall, SCREEN_HEIGHT + 20.0f);
            float x = hash01(i, 4) * SCREEN_WIDTH - fall * 0.25f + 15 * std::sin(t * 1.5f + i);
            x = wrap(x, -20, SCREEN_WIDTH + 20);

            float alpha = 0.85f * smooth(t, start, start + 0.3f);
            rr.draw(x, y, size, size, 0, glm::vec4(1, 1, 1, alpha));
        }
    }
}

void CutsceneRenderer::draw_subtitles(RectangleRenderer &rr, float t) {
    for (const Line &line : LINES) {
        if (t < line.start || t >= line.end)
            continue;

        float alpha = smooth(t, line.start, line.start + 0.15f) * (1 - smooth(t, line.end - 0.15f, line.end));
        std::string name = std::string(line.speaker) + ": ";
        float name_width = text_bold.measureWidth(name.c_str());

        // split the line into rows that fit on screen (first row also has the name in it)
        std::vector<std::string> rows(1);
        std::string word;
        std::string text = std::string(line.text) + " ";
        for (char ch : text) {
            if (ch != ' ') {
                word += ch;
                continue;
            }

            std::string attempt;
            if (rows.back().empty())
                attempt = word;
            else
                attempt = rows.back() + " " + word;

            float max_width = SUBTITLE_MAX_WIDTH;
            if (rows.size() == 1)
                max_width -= name_width;

            if (!rows.back().empty() && text_regular.measureWidth(attempt.c_str()) > max_width)
                rows.push_back(word);
            else
                rows.back() = attempt;
            word.clear();
        }

        // typing effect: how many letters are visible so far
        int letters_left = (int)((t - line.start) * TYPE_SPEED);
        float row_gap = 46;
        float y = 52;
        if (rows.size() > 1)
            y = 52 + row_gap * 0.5f * (rows.size() - 1);

        for (int r = 0; r < (int)rows.size(); r++) {
            float row_width = text_regular.measureWidth(rows[r].c_str());
            if (r == 0)
                row_width += name_width;
            float x = (SCREEN_WIDTH - row_width) / 2;

            if (r == 0) {
                glm::vec4 name_color = line.color;
                name_color.a = alpha;
                text_bold.draw(rr, name.c_str(), x, y, name_color);
                x += name_width;
            }

            int shown = std::clamp(letters_left, 0, (int)rows[r].size());
            letters_left -= shown + 1;
            text_regular.draw(rr, rows[r].substr(0, shown).c_str(), x, y, glm::vec4(1, 1, 1, alpha));
            y -= row_gap;
        }
    }
}

void CutsceneRenderer::render(RectangleRenderer &rr, float t) {
    // screen shake when the bolt lands, done by moving the viewport (subtitles don't shake)
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    float shake = 1 - progress(t, BOLT_IMPACT, BOLT_IMPACT + 0.35f);
    if (t >= BOLT_IMPACT && shake > 0) {
        int dx = (int)(10 * shake * std::sin(t * 90));
        int dy = (int)(7 * shake * std::cos(t * 75));
        glViewport(viewport[0] + dx, viewport[1] + dy, viewport[2], viewport[3]);
    }

    draw_sky(rr, t);
    draw_characters(rr, t);
    draw_effects(rr, t);

    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);

    // black bars top and bottom
    float bars = ease_out_cubic(progress(t, 0, 0.6f));
    glm::vec4 black(0, 0, 0, 1);
    rr.draw(0, SCREEN_HEIGHT - TOP_BAR * bars, SCREEN_WIDTH, TOP_BAR * bars, 0, black);
    rr.draw(0, 0, SCREEN_WIDTH, BOTTOM_BAR * bars, 0, black);

    draw_subtitles(rr, t);

    // fade in from black at the start, fade to white at the end
    rr.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(0, 0, 0, 1 - smooth(t, 0, 0.7f)));
    rr.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(1, 1, 1, smooth(t, 16.0f, CUTSCENE_HANDOFF)));
}

void CutsceneRenderer::render_handoff(RectangleRenderer &rr, float t) {
    float white = 1 - smooth(t, CUTSCENE_HANDOFF, CUTSCENE_END - 0.2f);
    if (white > 0)
        rr.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(1, 1, 1, white));
}

float CutsceneRenderer::card_slide_offset(float t) {
    if (t >= CUTSCENE_END)
        return 0;
    float p = progress(t, CUTSCENE_HANDOFF + 0.1f, CUTSCENE_END - 0.1f);
    return (1 - ease_out_back(p)) * (SCREEN_HEIGHT - CARD_Y + 20);
}

void CutsceneRenderer::exterminate() {
    glDeleteTextures(1, &background_texture);
    glDeleteTextures(2, cloud_textures);
    glDeleteTextures(1, &flag_texture);
    background_texture = 0;
    flag_texture = 0;
    cloud_textures[0] = 0;
    cloud_textures[1] = 0;

    finn_jump.sheet.exterminate();
    finn_attack.sheet.exterminate();
    ice_king_fly.sheet.exterminate();
    ice_king_attack.sheet.exterminate();
    penguin_walk.sheet.exterminate();
    ice_bolt.sheet.exterminate();
    ice_bolt_hit.sheet.exterminate();

    text_regular.exterminate();
    text_bold.exterminate();
}
