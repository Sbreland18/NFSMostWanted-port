// Photo Mode's free camera (runtime/kernel/photo_mode.h).
//
// sub_8243EAC0 (widescreen.cpp) multiplies a camera's view matrix by its projection and takes the
// planes it culls with from the product:
//     mr r5,r30              the projection
//     mr r4,r31              the view matrix, for row vectors
//     mr r3,r29
//     bl 0x8263ce30
// The free camera replaces the view matrix just before that call, so what it sees is drawn. View 1 is
// the player's camera. View 17 is the road's reflection of it, the same camera behind a mirrored
// world: W17 = Mirror x W1, so the mirror is found from the title's own two matrices and put before
// the free camera's.
//
// The title's world is in metres with z up, and its cameras' y axis points down (sub_8243EAC0 negates
// the projection's y scale); Photo Mode's y axes point up. The view's y is negated and the world turned
// to match, (x, z, -y) if the title's view mirrors the world and (x, z, y) if it does not.
#include "photo_view.h"

#include "guest_memory.h"
#include "photo_mode.h"

#include <bit>
#include <cstring>

namespace
{
    struct Matrix
    {
        float m[16];
    };

    Matrix Read(uint32_t address)
    {
        Matrix r;
        for (uint32_t i = 0; i < 16; i++)
            r.m[i] = std::bit_cast<float>(GuestMemory::Read32(address + 4 * i));
        return r;
    }

    void Write(uint32_t address, const Matrix& v)
    {
        for (uint32_t i = 0; i < 16; i++)
            GuestMemory::Write32(address + 4 * i, std::bit_cast<uint32_t>(v.m[i]));
    }

    Matrix Multiply(const Matrix& a, const Matrix& b)
    {
        Matrix r;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
            {
                double sum = 0;
                for (int k = 0; k < 4; k++)
                    sum += double(a.m[i * 4 + k]) * double(b.m[k * 4 + j]);
                r.m[i * 4 + j] = float(sum);
            }
        return r;
    }

    // The inverse of a rotation (or reflection) and a translation, for row vectors.
    Matrix InverseRigid(const Matrix& v)
    {
        Matrix r{};
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
                r.m[i * 4 + j] = v.m[j * 4 + i];
            r.m[12 + i] = float(-(double(v.m[12]) * v.m[i * 4] + double(v.m[13]) * v.m[i * 4 + 1] + double(v.m[14]) * v.m[i * 4 + 2]));
        }
        r.m[15] = 1.0f;
        return r;
    }

    float Determinant(const Matrix& v)
    {
        const float* m = v.m;
        return m[0] * (m[5] * m[10] - m[6] * m[9]) - m[1] * (m[4] * m[10] - m[6] * m[8]) + m[2] * (m[4] * m[9] - m[5] * m[8]);
    }

    // The title's world rows (x, y, z) <-> Photo Mode's (x, z, -+y).
    Matrix ToPhoto(const Matrix& v, float side)
    {
        Matrix r = v;
        for (int c = 0; c < 4; c++)
            r.m[4 + c] = v.m[8 + c], r.m[8 + c] = side * v.m[4 + c];
        return r;
    }

    Matrix FromPhoto(const Matrix& v, float side)
    {
        Matrix r = v;
        for (int c = 0; c < 4; c++)
            r.m[8 + c] = v.m[4 + c], r.m[4 + c] = side * v.m[8 + c];
        return r;
    }

    // The camera's y axis, down <-> up.
    void FlipY(Matrix& v)
    {
        for (int r = 0; r < 4; r++)
            v.m[r * 4 + 1] = -v.m[r * 4 + 1];
    }

    thread_local bool t_moved = false; // the free camera has view 1
    thread_local float t_zoom = 1.0f;
    thread_local Matrix t_own, t_free;
}

float ResolvePhotoView(uint32_t matrix, uint32_t view)
{
    if (view == 1)
    {
        [[maybe_unused]] static const bool scale = (Port::Photo::SetWorldScale(0.0254f), true); // metres
        const Matrix own = Read(matrix);
        const float side = Determinant(own) > 0.0f ? 1.0f : -1.0f; // y negated: the other hand
        Matrix photo = ToPhoto(own, side);
        FlipY(photo);
        float zoom = 1.0f;
        t_moved = Port::Photo::ResolveRowView(true, photo.m, &zoom);
        t_zoom = t_moved ? zoom : 1.0f;
        if (t_moved)
        {
            t_own = own;
            FlipY(photo);
            t_free = FromPhoto(photo, side);
            Write(matrix, t_free);
        }
        return t_zoom;
    }
    if (view != 17 || !t_moved)
        return 1.0f;
    Write(matrix, Multiply(Multiply(Read(matrix), InverseRigid(t_own)), t_free));
    return t_zoom;
}
