/* GT PSP EBOOT 0x0034f978 - GU 2D vertex emitter with optional colors & extra words (VFPU) */
#include "p2_vfpu_nodecomp.h"

void vfpu_gu_emit_colored_0034f978(u32 prim, const float *uv_matrix, u32 count, const float *uvs,
                                   const u32 *words, const float *colors, float alpha)
{
    int wide;
    u32 stride;
    u8 *vertices;
    float row0[3];
    float row1[3];
    s32 n;
    s32 i;

    if (count == 0u) {
        return;
    }
    wide = (words != 0);
    stride = wide ? 24u : 16u;
    vertices = gt_vfpu_gu_alloc_verts(count * stride);
    row0[0] = uv_matrix[0];
    row0[1] = uv_matrix[3];
    row0[2] = uv_matrix[6];
    row1[0] = uv_matrix[1];
    row1[1] = uv_matrix[4];
    row1[2] = uv_matrix[7];
    n = (s32)count;
    if (colors != 0) {
        if (n > 0) {
            for (i = 0; i < n; ++i) {
                u8 *at = vertices + (wide ? (8u + 24u * (u32)i) : (16u * (u32)i));
                u32 packed;
                float pt[3];
                float x;
                float y;
                float z = 0.0f;
                if (wide) {
                    __builtin_memcpy(at - 8, words, 8);
                    words += 2;
                }
                packed = gt_vfpu_pack_rgba8888(colors, alpha);
                colors += 4;
                pt[0] = uvs[0];
                pt[1] = uvs[1];
                pt[2] = 1.0f;
                uvs += 2;
                x = gt_vfpu_dot3(row0, pt);
                y = gt_vfpu_dot3(row1, pt);
                __builtin_memcpy(at + 0, &packed, 4);
                __builtin_memcpy(at + 4, &x, 4);
                __builtin_memcpy(at + 8, &y, 4);
                __builtin_memcpy(at + 12, &z, 4);
            }
        }
    } else {
        u32 color_word;
        __builtin_memcpy(&color_word, gen_arru8_00568e00 + 0x2c4, 4);
        if (n > 0) {
            for (i = 0; i < n; ++i) {
                u8 *at = vertices + (wide ? (8u + 24u * (u32)i) : (16u * (u32)i));
                float pt[3];
                float x;
                float y;
                float z = 0.0f;
                if (wide) {
                    __builtin_memcpy(at - 8, words, 8);
                    words += 2;
                }
                pt[0] = uvs[0];
                pt[1] = uvs[1];
                pt[2] = 1.0f;
                uvs += 2;
                x = gt_vfpu_dot3(row0, pt);
                y = gt_vfpu_dot3(row1, pt);
                __builtin_memcpy(at + 0, &color_word, 4);
                __builtin_memcpy(at + 4, &x, 4);
                __builtin_memcpy(at + 8, &y, 4);
                __builtin_memcpy(at + 12, &z, 4);
            }
        }
    }
    gt_vfpu_gu_emit_prim(prim, count, vertices, wide ? 0x19fu : 0x19cu);
}
