// The scene's camera, for what works on the finished scene: upscalers, frame generation, ray tracing.
//
// sub_8243EAC0 (r3 = the camera's matrices, r4 = its view) runs for each view before it is drawn. When it
// is done the matrices are at r3 (world to camera), r3 + 64 (camera to screen) and r3 + 128, their
// product, which culling uses:
//     addi r29,r31,128
//     mr r5,r30              r30 = r31 + 64
//     mr r4,r31
//     mr r3,r29
//     bl 0x8263ce30          camera x projection
// They are for row vectors (the translation is the last row). View 1 (r4 + 4) is the player's.
// widescreen.cpp owns the hook of sub_8243EAC0 and calls this afterwards, so the projection is
// that of the picture's own shape.
#include "scene_camera.h"

#include "guest_memory.h"
#include "kernel_video.h"

#include <bit>

void NoteSceneCamera(uint32_t matrices, uint32_t view)
{
    if (view != 1)
        return;
    const auto read = [](uint32_t matrix, float (&out)[16]) { // transposed: for column vectors
        for (uint32_t row = 0; row < 4; ++row)
            for (uint32_t column = 0; column < 4; ++column)
                out[column * 4 + row] = std::bit_cast<float>(GuestMemory::Read32(matrix + (row * 4 + column) * 4));
    };
    Video::SceneCamera camera;
    float world_to_view[16];
    read(matrices, world_to_view);
    read(matrices + 64, camera.view_to_clip);
    read(matrices + 128, camera.world_to_clip);
    for (int axis = 0; axis < 3; ++axis) // the rotation's transpose times the translation, negated
        for (int k = 0; k < 3; ++k)
            camera.eye[axis] -= world_to_view[k * 4 + axis] * world_to_view[k * 4 + 3];
    Video::SetSceneCamera(Video::SwapsIssued() + 1, camera);
}
