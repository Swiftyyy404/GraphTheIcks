Put game audio files (WAV, MP3, or FLAC) in this folder.
CMake copies this folder beside the executable when building.

Play a sound once when an event occurs:

```cpp
#include "audio.h"

audio::play_sound("sounds/purchase.wav");
```

The file must exist; no audio clips are bundled yet. Paths are relative to the
working directory, so launch from the project root or the executable's directory.
