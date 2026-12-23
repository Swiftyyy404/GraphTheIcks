<div align="center">

# ⚔️ LANE TIME ⚔️

**The Ice King wants your treehouse. You have four lanes, thirty coins and a very stretchy dog.**

A lane-defense game set in the Land of Ooo, written from scratch in C++ and OpenGL. No game engine.

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![OpenGL 3.3 Core](https://img.shields.io/badge/OpenGL-3.3_Core-5586A4?logo=opengl&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.10+-064F8C?logo=cmake&logoColor=white)
![Windows](https://img.shields.io/badge/Platform-Windows-0078D4)

<img src="docs/media/gameplay.gif" alt="Wave three: Finn and Flame Princess hold four lanes against Gunter, the Ice King and Marceline" width="836">

[**The game**](#-the-game) · [**Under the hood**](#-under-the-hood) · [**How to run**](#-how-to-run) · [**Project layout**](#-project-layout)

</div>

---

## 📺 Previously, in the Land of Ooo...

<div align="center">
<img src="docs/media/cutscene.gif" alt="Opening cutscene: the Ice King flies in, argues with Finn and fires an ice bolt" width="684">
</div>

Every new game opens with an 18-second cutscene: snow, screen shake, typewriter subtitles and one penguin saying "Wenk." It isn't a video file. The game draws every frame live.

## 🎮 The game

Spend coins on heroes, drop them into lanes, and survive **three waves**. Defeated enemies leave a coin behind, but a hero has to walk over it to collect it. If one enemy gets past the fence, the treehouse is lost.

The twist is that you don't just place heroes and watch. **Enemy shots can be dodged**, so you select a lane and make its heroes jump or duck in time. A dodging hero can't attack, so every dodge costs you damage.

### Your heroes

| | Hero | Cost | Health | Role |
|:---:|---|:---:|:---:|---|
| <img src="docs/media/finn.gif" height="72" alt="Finn"> | **Finn** | 10 | 5 | Walks up to enemies and hits them with a sword |
| <img src="docs/media/flame_princess.gif" height="72" alt="Flame Princess"> | **Flame Princess** | 20 | 5 | Throws fireballs down the lane from a distance |
| <img src="docs/media/jake.gif" height="72" alt="Jake"> | **Jake** | 30 | 7 | A living wall. Goes exactly where you click, in a lane that already has an attacker |

### Their problem

| | Enemy | Health | Damage | How to deal with it |
|:---:|---|:---:|:---:|---|
| <img src="docs/media/ice_king.gif" height="72" alt="Ice King"> | **Ice King** | 5 | 1 | Ice bolts fly high, so **duck** |
| <img src="docs/media/gunter.gif" height="72" alt="Gunter"> | **Gunter** | 5 | 1 | Bottles fly low, so **jump** |
| <img src="docs/media/marceline.gif" height="72" alt="Marceline"> | **Marceline** | 7 | 2 | Fast, tough and up close. Can't be dodged, only fought |

### Controls

| Input | Action |
|---|---|
| **Click a card**, then **a lane** | Place that hero |
| **Click a lane** with no card selected | Select or deselect it (you can select several) |
| **W** or **↑** | Heroes in the selected lanes jump |
| **S** or **↓** | Heroes in the selected lanes duck |
| **Esc** | Pause or resume |

## 🔧 Under the hood

About 4,100 lines of C++, built on one idea: **the game is a state, and every frame is a transition.** Input and time change the state, then the renderer draws whatever the state says.

```mermaid
flowchart LR
    I["🖱️ Input<br/><i>mouse + keys</i>"] --> T
    D["⏱️ Delta time"] --> T
    T["<b>Transition</b><br/>move · attack · collide<br/>spawn waves · win / lose"] --> S
    S[("<b>State</b><br/>heroes · enemies · shots<br/>coins · lanes · cards")] --> R["<b>Renderer</b>"]
    R --> F["🖼️ Frame"]
    S -. next frame .-> T
```

### One draw call to rule them all

The codebase contains exactly **one `glDrawArrays` call** and **one shader program**. Characters, text, health bars, menus, snowflakes and even the hearts floating over the Ice King all go through the same textured, tinted rectangle:

```cpp
void draw(x, y, width, height, texture, tint, uvRect);
```

- **Animation** moves the UV rectangle across a sprite sheet.
- **Text** is baked into a glyph atlas from a `.ttf`. A texture swizzle makes the single-channel atlas read as white with alpha, so text needs no shader of its own.
- **The cutscene flag** is one image cut into 12 strips, each following a sine wave slightly behind its neighbour.

### Details worth a look

| Problem | Solution | Where |
|---|---|---|
| Projectiles should leave the hand on the right animation frame, even if the game stutters | Fire when the timer *crosses* the release moment, so a shot is never skipped or doubled | [Player.c++](state/Entity/Player.c++), [Enemy.c++](state/Entity/Enemy.c++) |
| A dodged shot shouldn't hit the hero when they land | The shot remembers it was dodged until it has passed everyone it is touching | [EnemyArrow.c++](state/EnemyArrow.c++) |
| Waves should feel different each time but stay balanced | Each wave has a fixed set of enemies; order, lanes and spawn times are random | [WaveManager.c++](transition/WaveManager.c++) |
| Cutscene effects need randomness without storing particles | The scene is a function of time, and a small hash function gives each snowflake its own path | [CutsceneRenderer.c++](ui/render/CutsceneRenderer.c++) |
| The window can be resized to any shape | The game runs in fixed 1900×1000 coordinates and maps the mouse back into them | [InputHandler.c++](transition/InputHandler.c++) |

### Built with

[GLFW](https://www.glfw.org/) for the window and input · [GLAD 2](https://github.com/Dav1dde/glad) to load OpenGL · [GLM](https://github.com/g-truc/glm) for maths · [stb](https://github.com/nothings/stb) for images and fonts · [miniaudio](https://miniaud.io/) for sound · [Pixelify Sans](https://fonts.google.com/specimen/Pixelify+Sans) for lettering

## 🚀 How to run

You need Windows, [Git](https://git-scm.com/), [CMake](https://cmake.org/download/), [Python](https://www.python.org/downloads/) and a [MinGW-w64](https://winlibs.com/) compiler on your `PATH`. Run everything in PowerShell.

### First-time setup

Get the code and its libraries:

```powershell
git clone https://github.com/Swiftyyy404/GraphTheIcks.git
cd GraphTheIcks

git clone --depth 1 --branch 3.5.1 https://github.com/glfw/glfw.git external/glfw-3.5.1
git clone --depth 1 --branch 1.0.3 https://github.com/g-truc/glm.git external/glm
curl.exe -L -o external/third_party/stb_image.h https://raw.githubusercontent.com/nothings/stb/master/stb_image.h
curl.exe -L -o external/third_party/stb_truetype.h https://raw.githubusercontent.com/nothings/stb/master/stb_truetype.h

pip install glad2
python -m glad --api gl:core=3.3 --out-path external/glad c --header-only
```

Then configure the build:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
```

### To compile

```sh
cmake --build build --target OpenGLStarter
```

### To run

```powershell
.\build\OpenGLStarter.exe
```

Run it from the project root so the game can find its sprites, fonts and sounds.

## 📁 Project layout

```text
main.c++        Window setup and the main loop
State.h         Everything the game knows at any moment
CONSTANTS.h     Speeds, costs, sizes and timings: tweak the balance here
state/          Heroes, enemies, projectiles, coins, cards, audio
transition/     Input, game rules and waves: how one state becomes the next
ui/             Rectangle, text and sprite sheet drawing, plus the menus
ui/render/      One small renderer per thing on screen
sprites/  sounds/  fonts/
```

The team's original design notes are in [docs/TEAM_NOTES.md](docs/TEAM_NOTES.md).

## 💚 Credits

Made by a team of friends who take penguins very seriously. Meet the [contributors](https://github.com/Swiftyyy404/GraphTheIcks/graphs/contributors).

<sub>Lane Time is a non-commercial fan project. Adventure Time and its characters belong to Cartoon Network, which is not affiliated with this project.</sub>
