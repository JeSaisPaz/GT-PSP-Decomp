/* GT PSP EBOOT (EU UCES01245 v2.00) - Allegrex VFPU functions (no Ghidra decomp). */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_P2_VFPU_NODECOMP_H
#define GT_P2_VFPU_NODECOMP_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

/* Global GU state block (EBOOT 0x00568e00 / vaddr 0x08D6CE00) and command block (0x005690e0 / 0x08D6D0E0). */
extern u8 gen_arru8_00568e00[];
extern u8 gen_arru8_005690e0[];
extern u32 gen_data_00569df0;

/* Matrix stack lookup helpers in band b13. */
extern const float *FUN_00352fac(void *cmd_block, u32 slot, u32 flag);
extern const float *FUN_00352ec0(void *cmd_block, u32 index);

/* Exact Allegrex 4x4 matrix * 4-vector transform (transpose=0 -> E100, transpose=1 -> M100). */
static __inline__ __attribute__((unused)) void gt_vfpu_tfm4(float *out, const float *m, const float *v, int transpose)
{
#if defined(__mips__)
    if (transpose) {
        __asm__ volatile(
            "lv.q C100.q, 0(%1)\n\t"
            "lv.q C110.q, 16(%1)\n\t"
            "lv.q C120.q, 32(%1)\n\t"
            "lv.q C130.q, 48(%1)\n\t"
            "lv.s S000.s, 0(%2)\n\t"
            "lv.s S001.s, 4(%2)\n\t"
            "lv.s S002.s, 8(%2)\n\t"
            "lv.s S003.s, 12(%2)\n\t"
            "vtfm4.q C010.q, M100.q, C000.q\n\t"
            "svl.q C010.q, 12(%0)\n\t"
            "svr.q C010.q, 0(%0)\n\t"
            : : "r"(out), "r"(m), "r"(v) : "memory"
        );
    } else {
        __asm__ volatile(
            "lv.q C100.q, 0(%1)\n\t"
            "lv.q C110.q, 16(%1)\n\t"
            "lv.q C120.q, 32(%1)\n\t"
            "lv.q C130.q, 48(%1)\n\t"
            "lv.s S000.s, 0(%2)\n\t"
            "lv.s S001.s, 4(%2)\n\t"
            "lv.s S002.s, 8(%2)\n\t"
            "lv.s S003.s, 12(%2)\n\t"
            "vtfm4.q C010.q, E100.q, C000.q\n\t"
            "svl.q C010.q, 12(%0)\n\t"
            "svr.q C010.q, 0(%0)\n\t"
            : : "r"(out), "r"(m), "r"(v) : "memory"
        );
    }
#else
    float res[4];
    int i;
    for (i = 0; i < 4; ++i) {
        float c0 = transpose ? m[i * 4 + 0] : m[0 * 4 + i];
        float c1 = transpose ? m[i * 4 + 1] : m[1 * 4 + i];
        float c2 = transpose ? m[i * 4 + 2] : m[2 * 4 + i];
        float c3 = transpose ? m[i * 4 + 3] : m[3 * 4 + i];
        res[i] = gt_vdot4(c0, v[0], c1, v[1],
            c2, v[2], c3, v[3]);
    }
    __builtin_memcpy(out, res, 16);
#endif
}

/* Exact Allegrex 3-component dot product (vdot.t). */
static __inline__ __attribute__((unused)) float gt_vfpu_dot3(const float a[3], const float b[3])
{
#if defined(__mips__)
    float res;
    __asm__ volatile(
        "lv.s S000.s, 0(%1)\n\t"
        "lv.s S001.s, 4(%1)\n\t"
        "lv.s S002.s, 8(%1)\n\t"
        "lv.s S010.s, 0(%2)\n\t"
        "lv.s S011.s, 4(%2)\n\t"
        "lv.s S012.s, 8(%2)\n\t"
        "vdot.t S020.s, C000.t, C010.t\n\t"
        "sv.s S020.s, %0\n\t"
        : "=m"(res) : "r"(a), "r"(b) : "memory"
    );
    return res;
#else
    return gt_vdot4(a[0], b[0], a[1], b[1], a[2], b[2], 0.0f, 0.0f);
#endif
}

/* Exact Allegrex RGBA float4 -> ABGR8888 pack (vsat0.q, vmul.q (255,255,255,alpha*255), vf2in.q 23, vi2uc.q). */
static __inline__ __attribute__((unused)) u32 gt_vfpu_pack_rgba8888(const float *rgba, float alpha)
{
#if defined(__mips__)
    u32 packed;
    __asm__ volatile(
        "lv.q C010.q, 0(%1)\n\t"
        "mtv %2, S103.s\n\t"
        "vfim.s S100.s, 255.0\n\t"
        "vfim.s S101.s, 255.0\n\t"
        "vfim.s S102.s, 255.0\n\t"
        "vmul.s S103.s, S103.s, S100.s\n\t"
        "vsat0.q C010.q, C010.q\n\t"
        "vmul.q C010.q, C010.q, C100.q\n\t"
        "vf2in.q C010.q, C010.q, 23\n\t"
        "vi2uc.q S030.s, C010.q\n\t"
        "mfv %0, S030.s\n\t"
        : "=r"(packed) : "r"(rgba), "r"(gt_fpu_bits(alpha)) : "memory"
    );
    return packed;
#else
    float scales[4];
    u32 out = 0;
    int i;
    scales[0] = 255.0f;
    scales[1] = 255.0f;
    scales[2] = 255.0f;
    scales[3] = gt_fpu_mul(alpha, 255.0f);
    for (i = 0; i < 4; ++i) {
        float c = rgba[i];
        u32 byte_v;
        if (c < 0.0f) c = 0.0f;
        else if (c > 1.0f) c = 1.0f;
        /* vf2in rounds at the 23rd fractional bit; vi2uc drops all 23, so the byte is truncated. */
        c = gt_fpu_mul(c, scales[i]);
        if (c < 0.0f) byte_v = 0u;
        else if (!(c < 255.0f)) byte_v = 255u;
        else byte_v = (u32)c;
        out |= (byte_v << (i * 8));
    }
    return out;
#endif
}

/* Bit-exact 4x4 matrix copy (overlap-safe via temp buffer, matching lv.q + svl.q/svr.q). */
static __inline__ __attribute__((unused)) void gt_vfpu_copy_mat4(void *dst, const void *src, int transpose)
{
    u32 in[16];
    u32 out[16];
    int r, c;
    __builtin_memcpy(in, src, 64);
    if (transpose) {
        for (r = 0; r < 4; ++r)
            for (c = 0; c < 4; ++c)
                out[r * 4 + c] = in[c * 4 + r];
    } else {
        __builtin_memcpy(out, in, 64);
    }
    __builtin_memcpy(dst, out, 64);
}

/* Emit a 4-word GE primitive command sequence (BASE, VADDR, VTYPE, PRIM) into the GU display list. */
static __inline__ __attribute__((unused)) void gt_vfpu_gu_emit_prim(u32 prim, u32 count, const void *vertices, u32 vtype)
{
    u32 list_address;
    u32 *list;
    __UINTPTR_TYPE__ vaddr = (__UINTPTR_TYPE__)vertices;
    __builtin_memcpy(&list_address, gen_arru8_00568e00 + 0x5c, sizeof(list_address));
    list = gt_ptr_from_u32(list_address);
    list[0] = 0x10000000u | (u32)(((vaddr >> 24) & 0xffu) << 16);
    list[1] = 0x01000000u | (u32)(vaddr & 0x00ffffffu);
    list[2] = 0x12000000u | vtype;
    list[3] = 0x04000000u | ((prim & 7u) << 16) | (count & 0xffffu);
    list_address += 16;
    __builtin_memcpy(gen_arru8_00568e00 + 0x5c, &list_address, sizeof(list_address));
}

/* Allocate `bytes` downward from the GU temporary vertex stack at kGuState + 0x60. */
static __inline__ __attribute__((unused)) u8 *gt_vfpu_gu_alloc_verts(u32 bytes)
{
    u32 cur;
    __builtin_memcpy(&cur, gen_arru8_00568e00 + 0x60, sizeof(cur));
    cur -= bytes;
    __builtin_memcpy(gen_arru8_00568e00 + 0x60, &cur, sizeof(cur));
    return gt_ptr_from_u32(cur);
}

void vfpu_mat4_mul_vec4_00346774(float *out, const float *m, const float *v);
void vfpu_gu_emit_uv_0034f898(u32 prim, const float *uv_matrix, u32 count, const float *uvs);
void vfpu_gu_emit_colored_0034f978(u32 prim, const float *uv_matrix, u32 count, const float *uvs, const u32 *words, const float *colors, float alpha);
void vfpu_gu_emit_uv_ext_0034fd2c(u32 prim, const float *uv_matrix, u32 count, const float *uvs, const u32 *extra_words);
void vfpu_copy_mat4_slot_003526f8(void *self, void *out, u32 transpose, u32 flag, u32 slot);
void vfpu_copy_active_mat4_003527b0(const void *self, void *dst);
void vfpu_tfm_point3_00356558(u32 slot, float *out, const float *point, u32 plain, u32 flag);
void vfpu_tfm_dir3_003565e0(u32 slot, float *out, const float *dir, u32 plain, u32 flag);
void vfpu_tfm_vec4_slot_00356668(u32 slot, float *out, const float *vec, u32 transpose, u32 flag);
void vfpu_tfm_point3_cur_003566f0(float *out, const float *point);
void vfpu_tfm_point3_stack_003567a8(float *out, const float *point);
void vfpu_tfm_vec4_stack_003567f0(float *out, const float *vec);

#endif
