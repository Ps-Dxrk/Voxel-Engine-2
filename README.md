Scraped the previous project, it was trash

# Voxel Engine

A high-performance, multi-threaded procedural voxel engine built from scratch in C++ and Modern OpenGL.

## Features

- **Procedural Chunk Generation:** Multi-threaded world generation to prevent main thread stuttering.
- **Modern OpenGL Backend:** Efficient rendering pipeline and shader management.
- **Optimizations:**
  - **Neighboring Face Culling:** Only generates meshes for exposed block faces.
  - **Frustum Culling:** Skips rendering chunks outside the camera's view.
  - **Backface Culling:** Discards non-visible geometry at the GPU level.
- **Block System:** Flexible structure with 4 initial block types.
- **GUI & Logging:** Integrated Dear ImGui for debug UI and spdlog for logging.

## Tech Stack

- C++
- Modern OpenGL
- Dear ImGui
- spdlog

## Future Plans

- Infinite world streaming
- Lighting and ambient occlusion
- Player physics and collision detection
- Texture atlas support
- Block placing and breaking mechanics

---

## Changelog

### v1.0.0
- Rebuilt codebase from scratch for better performance and structure.
- Added multi-threaded procedural chunk generation.
- Implemented Modern OpenGL rendering backend.
- Added neighboring face, frustum, and backface culling optimizations.
- Added support for 4 core block types.
- Integrated ImGui and spdlog for debugging and logging.