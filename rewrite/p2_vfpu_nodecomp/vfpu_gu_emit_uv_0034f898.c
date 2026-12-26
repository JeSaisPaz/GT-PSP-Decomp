/* GT PSP EBOOT 0x0034f898 - GU 2D affine-transformed vertex emitter (VFPU) */
#include "p2_vfpu_nodecomp.h"

void vfpu_gu_emit_uv_0034f898(u32 prim, const float *uv_matrix, u32 count, const float *uvs)
{
    u8 *vertices;
    u32 color_word;
    float row0[3];
    float row1[3];
    s32 n;
    s32 i;

    if (count == 0u) {
        return;
    }
    vertices = gt_vfpu_gu_alloc_verts(count << 4);
    __builtin_memcpy(&color_word, gen_arru8_00568e00 + 0x2c4, 4);
    row0[0] = uv_matrix[0];
    row0[1] = uv_matrix[3];
    row0[2] = uv_matrix[6];
    row1[0] = uv_matrix[1];
    row1[1] = uv_matrix[4];
    row1[2] = uv_matrix[7];
    n = (s32)count;
    if (n > 0) {
        u8 *dst = vertices;
        for (i = 0; i < n; ++i) {
            float pt[3];
            float x;
            float y;
            float z = 0.0f;
            pt[0] = uvs[0];
            pt[1] = uvs[1];
            pt[2] = 1.0f;
            uvs += 2;
            x = gt_vfpu_dot3(row0, pt);
            y = gt_vfpu_dot3(row1, pt);
            __builtin_memcpy(dst + 0, &color_word, 4);
            __builtin_memcpy(dst + 4, &x, 4);
            __builtin_memcpy(dst + 8, &y, 4);
            __builtin_memcpy(dst + 12, &z, 4);
            dst += 16;
        }
    }
    gt_vfpu_gu_emit_prim(prim, count, vertices, 0x19cu);
}
