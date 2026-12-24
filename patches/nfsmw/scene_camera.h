#pragma once
#include <cstdint>

// The camera matrices of `view` are complete at guest address `matrices` (scene_camera.cpp).
void NoteSceneCamera(uint32_t matrices, uint32_t view);
