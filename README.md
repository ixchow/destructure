# Destructure From Motion

An interactive video installation.

Originally prepared as an exercise for the course "Art That Learns" (2009); updated for temporary installation in the Gates Hillman Center for Next Generation Technologies (2009/2010). Temporary has lasted until 2025.

Presented here updated to compile on modern Linux distributions.

## Building

Requires SDL2 (for OpenGL context creation); opencv (for camera access and optical flow).

Was originally written against SDL1.2 and OpenCV 1.x but has been quickly ported to SDL2 and OpenCV 4-ish.

```
#on Debian:
apt install libsdl2-dev libopencv-dev
```

## Changes

Things I had to change to work on a modern system (mostly against modern OpenCV):

- Move to SDL2 because (paradoxically?) SDL1.2 can't request an old OpenGL version.
- `Graphics.hpp` now uses different defines to avoid using system glext.h
- `flow_player.cpp` opencv headers changed
- `Vector.hpp`'s perpendicular function updated to not use `make_vector` (and to only work on 2-vectors) [not used by this code as far as I noticed]
- `Player.cpp` added namespaces to multitexture extensions to avoid clashing with system GL header.
- `flow_player.cpp` and `Player.cpp` use new opencv capture API
- `Player.cpp` includes updated for modern opencv
  - moved to cv::Mat for frame storage
- BIG CHANGE: optical flow computation changed from `cvCalcOpticalFlowHS( b, a, 1, velx, vely, 1.0f, cvTermCriteria(CV_TERMCRIT_ITER, 10, 0.1f));` to `cv::optflow::calcOpticalFlowSF`.
  - moved to computing optical flow on RGB frames instead of greyscale
- BIG CHANGE: fixed a bug in frame waiting that was reading captured frame multiple times.
- BIG CHANGE: re-tuned velocity computation to account for the two above changes.
- TODO: likely will have to tune optical flow for performance on target machine.
