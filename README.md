# Destructure From Motion

An interactive video installation.

Originally prepared as an exercise for the course "Art That Learns" (2009); updated for temporary installation in the Gates Hillman Center for Next Generation Technologies (2009/2010). Temporary has lasted until 2025.

Presented here updated to compile on modern Linux distributions.

## Building

Requires SDL1.2 or a compatibility shim for it (OpenGL context creation); opencv (for camera access and optical flow).

```
#on Debian:
apt install libsdl1.2-compat-dev libopencv-dev
```

## Changes

Things I had to change to work on a modern system (mostly against modern OpenCV):

- (TODO) Move to SDL2 because (paradoxically?) SDL1.2 can't request an old OpenGL version.
- `Graphics.hpp` now uses different defines to avoid using system glext.h
- `flow_player.cpp` opencv headers changed
- `Vector.hpp`'s perpendicular function updated to not use `make_vector` (and to only work on 2-vectors)
- `Player.cpp` added namespaces to multitexture extensions to avoid clashing with system GL header.
- `flow_player.cpp` and `Player.cpp` use new capture opencv capture API
- `Player.cpp` includes updated for modern opencv
  - moved to cv::Mat for frame storage
- BIG CHANGE: optical flow computation changed from `cvCalcOpticalFlowHS( b, a, 1, velx, vely, 1.0f, cvTermCriteria(CV_TERMCRIT_ITER, 10, 0.1f));` to...
- BIG CHANGE: fixed a bug in frame waiting that was reading captured frame multiple times

