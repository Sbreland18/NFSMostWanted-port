#pragma once
#include <cstdint>

// Photo Mode's free camera (photo_view.cpp): rewrites the view matrix at guest address `matrix`
// that `view` is about to be drawn with. Returns what the field of view's tangent is scaled by.
float ResolvePhotoView(uint32_t matrix, uint32_t view);
