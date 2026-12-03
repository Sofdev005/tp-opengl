# The Last Lighthouse — Project Guide

## Project summary

An interactive OpenGL 3.3 scene built with C++17. Explore a low-poly island at night with a moving lighthouse beam, lit cottages, a procedural animated ocean, stars, fog, bloom, rain, and optional dreamlike post-processing. The main scene uses the authored `models/LightHouseIsland.glb` model.

The application is built with CMake. `src/main.cpp` is the active application entry point; the older `main_TP1.cpp`, `main_Tp2_Niveau3.cpp`, and `Tp3_main.cpp` files are standalone course exercises and are not included in the `app` target.

<img width="1366" height="696" alt="capture_scene_3" src="https://github.com/user-attachments/assets/faacb6b0-5d8b-4695-8826-131e02da485e" />

## Build and run

Open this folder in Visual Studio as a CMake project. Select the `app` target and a configuration such as `x64-Debug`, then build and run it. CMake links GLFW, OpenGL, Assimp, and Windows Multimedia (`winmm`), and copies `shaders/`, `models/`, and `assets/` beside the executable.

Place the looping rain audio file at `assets/audio/rain.mp3`. The app checks both its runtime assets folder and the project assets folder at startup. Restart the app after adding or replacing the file.

Audio levels are saved in `audio_settings.txt` beside the running executable. Beacon and sparkle position files are saved under the executable's `assets/` folder.

## Controls

| Key | Action |
| --- | --- |
| W / A / S / D | Move the camera |
| Mouse | Look around while the cursor is captured |
| Space / Left Ctrl | Move up / down |
| Shift | Move faster |
| Caps Lock | Release or capture the mouse cursor |
| Tab | Show or hide the HUD |
| Scroll wheel | Zoom the camera |
| P | Toggle the lighthouse beacon |
| L | Toggle cottage lights |
| M | Toggle moonlight |
| G | Toggle fog |
| + / - | Increase / decrease fog density |
| F | Toggle scene wireframe |
| V | Toggle VSync |
| X | Toggle the surreal dream visual effect |
| R | Toggle rain particles and the looping rain MP3 |
| J | Toggle wind and ocean ambience |
| K | Enable or mute dream tones (played while X is on) |
| 1 / 2 / 3 | Select wind / rain / dream audio level |
| Z / C | Lower / raise the selected audio level |
| 0 | Save audio levels |
| B | Enter or leave beacon positioning mode |
| T | Enter or leave sparkle positioning mode |
| Arrow keys | Move the selected beacon or sparkle emitter on X/Z |
| Page Up / Page Down | Move the selected beacon or sparkle emitter on Y |
| O | Save the selected beacon or sparkle position |
| Esc | Quit |

Position editing remains available, but its editing panel has been removed from the HUD. Use Tab to hide the HUD without disabling scene controls.

## Source files

| File | Purpose |
| --- | --- |
| `src/main.cpp` | Creates the window, camera, input controls, render loop, lights, and effect toggles. |
| `src/AudioMixer.h`, `src/AudioMixer.cpp` | Mix generated ambience and dream tones; loop the user-provided rain MP3 and apply saved volume levels. |
| `src/Scene.h` | Loads the island model and creates the procedural animated ocean. |
| `src/Model.h` | Imports GLB/glTF meshes and materials with Assimp; provides model-node and house bounds. |
| `src/Mesh.h` | Owns OpenGL vertex/index buffers and draws a mesh. |
| `src/Primitives.h` | Supplies basic generated geometry such as a cube. |
| `src/Camera.h` | Free-fly camera movement, mouse look, projection, and zoom. |
| `src/Shader.h` | Loads, compiles, links, and sets uniforms on GLSL programs. |
| `src/Lighting.h` | Directional, point, spot-light, fog, and material settings. |
| `src/Transform.h` | Hierarchical transforms for lighthouse components. |
| `src/Skybox.h` | Procedural night sky and animated stars. |
| `src/SceneOverlay.h` | Draws the hideable HUD, control hints, effect states, FPS, and audio levels. |
| `src/BloomPipeline.h` | HDR framebuffer, bright-pass blur, bloom, and fullscreen compositing. |
| `src/LighthouseBeam.h` | Visible lighthouse beam geometry and shader. |
| `src/HouseFireflies.h` | Sparkle particles around cottage emitters and saved emitter offset. |
| `src/Rain.h` | Camera-centered falling rain particle system. |
| `src/Texture.h` | Image texture loading and mipmap setup utility. |
| `src/stb_image.cpp` | Builds the stb_image implementation used for image loading. |
| `src/main_TP1.cpp`, `src/main_Tp2_Niveau3.cpp`, `src/Tp3_main.cpp` | Earlier standalone OpenGL exercises; not built into the lighthouse app. |

## Shader files

| File | Purpose |
| --- | --- |
| `shaders/scene.vert`, `shaders/scene.frag` | Transform and shade the island and water; lighting, fog, water waves, and bright-pass output. |
| `shaders/skybox.vert`, `shaders/skybox.frag` | Render the stylized night sky and stars. |
| `shaders/fireflies.vert`, `shaders/fireflies.frag` | Animate and glow the cottage sparkles. |
| `shaders/rain.vert`, `shaders/rain.frag` | Move, size, and shade rain streak particles. |
| `shaders/beam.vert`, `shaders/beam.frag` | Render the lighthouse beam and its bloom contribution. |
| `shaders/fullscreen.vert` | Shared fullscreen pass for bloom processing. |
| `shaders/bloom_blur.frag`, `shaders/bloom_composite.frag` | Blur bright pixels, combine bloom, and apply the optional dreamlike image distortion. |
| `shaders/ui.vert`, `shaders/ui.frag` | Render the HUD text and panels. |
| `shaders/triangle.vert`, `shaders/triangle.frag` | Shaders retained for the earlier triangle exercise. |

## Project assets

- `models/LightHouseIsland.glb` — active island, lighthouse, and cottage model.
- `models/lighthouse.glb` — earlier model retained in the project.
- `assets/audio/rain.mp3` — user-provided looping rain sound.
- `assets/damier.png` — checkerboard image retained as a texture example.
- `extern/` — GLFW, GLAD, GLM, and stb_image dependencies.

The original proposal's visual goals are a mysterious, melancholic, cinematic night scene with a stylized island, warm lighthouse light, moonlight, fog, and interactive camera and lighting controls.
