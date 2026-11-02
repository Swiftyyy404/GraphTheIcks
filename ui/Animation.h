#pragma once

// for looping animation like walking aw standing maslan
inline int looping_frame(float time, float fps, int frameCount) {
    return static_cast<int>(time * fps) % frameCount;
}

//for animations that play once and done like jump or crouch
inline int oneshot_frame(float time, float duration, int frameCount) {
    const int frame = static_cast<int>(time / duration * frameCount);

    if(frame > frameCount-1)    return frameCount - 1;
    if(frame < 0)   return 0;
    return frame;
}

/*
Inline functions 3ashan keda mesh lazem yekon defined fel cpp file.
*/
