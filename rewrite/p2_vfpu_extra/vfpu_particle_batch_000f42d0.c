/* GT PSP EBOOT 0x000f42d0 - Emit transformed particle ring quads (VFPU perspective/color math) */
#include "p2_vfpu_extra.h"

#if defined(__mips__)
static void gt_vfpu_extra_particle_ratios(const GtVfpuExtraParticle *particle,
                                          const GtVfpuExtraView *view,
                                          float scale,
                                          float out[3])
{
    float denominator = particle->position_value;
    u32 scale_bits;
    u32 denominator_bits;

    if (denominator < 1.0f) {
        denominator = 1.0f;
    }
    scale_bits = gt_fpu_bits(scale);
    denominator_bits = gt_fpu_bits(denominator);
    __asm__ volatile(
        "mtv $0, S013.s\n\t"
        "vmov.s S003.s, S013.s\n\t"
        "lv.s S000.s, 224(%1)\n\t"
        "lv.s S001.s, 228(%1)\n\t"
        "lv.s S002.s, 232(%1)\n\t"
        "lv.s S010.s, 0(%0)\n\t"
        "lv.s S011.s, 4(%0)\n\t"
        "lv.s S012.s, 8(%0)\n\t"
        "vsub.q C010.q, C010.q, C000.q\n\t"
        "vmov.q C000.q, C010.q\n\t"
        "vdot.t S000.s, C010.t, C010.t\n\t"
        "vmov.s S100.s, S000.s\n\t"
        "mtv %5, S020.s\n\t"
        "mtv %4, S010.s\n\t"
        "mtv %8, S023.s\n\t"
        "mtv %6, S021.s\n\t"
        "mtv %7, S022.s\n\t"
        "vdiv.s S000.s, S020.s, S010.s\n\t"
        "vdiv.s S001.s, S021.s, S010.s\n\t"
        "vdiv.s S002.s, S022.s, S010.s\n\t"
        "vdiv.s S003.s, S023.s, S010.s\n\t"
        "vmov.q C020.q, C000.q\n\t"
        "mtv %8, S033.s\n\t"
        "mtv %9, S030.s\n\t"
        "mtv %3, S010.s\n\t"
        "mtv %10, S031.s\n\t"
        "mtv %11, S032.s\n\t"
        "vexp2.t C020.t, C000.t\n\t"
        "vscl.q C030.q, C030.q, S010.s\n\t"
        "vone.q C010.q\n\t"
        "vsub.q C020.q, C020.q, C010.q\n\t"
        "vmov.q C000.q, C020.q\n\t"
        "vdiv.s S000.s, S030.s, S020.s\n\t"
        "vdiv.s S001.s, S031.s, S021.s\n\t"
        "vdiv.s S002.s, S032.s, S022.s\n\t"
        "vdiv.s S000.s, S000.s, S100.s\n\t"
        "vdiv.s S001.s, S001.s, S100.s\n\t"
        "vdiv.s S002.s, S002.s, S100.s\n\t"
        "vdiv.s S003.s, S003.s, S100.s\n\t"
        "sv.s S000.s, 0(%2)\n\t"
        "sv.s S001.s, 4(%2)\n\t"
        "sv.s S002.s, 8(%2)\n\t"
        : : "r"(particle), "r"(view), "r"(out), "r"(scale_bits), "r"(denominator_bits),
            "r"(0x4702c753u), "r"(0x471beda4u), "r"(0x4730442eu), "r"(0x3f800000u),
            "r"(0x59682a88u), "r"(0x5a0b8105u), "r"(0x5a8115f2u) : "memory");
}
#else
static void gt_vfpu_extra_particle_ratios(const GtVfpuExtraParticle *particle,
                                          const GtVfpuExtraView *view,
                                          float scale,
                                          float out[3])
{
    float denominator = particle->position_value;
    float delta[3];
    float distance2;
    float div0;
    float div1;
    float div2;
    float exp0;
    float exp1;
    float exp2;
    float sub0;
    float sub1;
    float sub2;
    float c0;
    float c1;
    float c2;

    if (denominator < 1.0f) {
        denominator = 1.0f;
    }
    delta[0] = gt_fpu_sub(particle->pos[0], view->origin[0]);
    delta[1] = gt_fpu_sub(particle->pos[1], view->origin[1]);
    delta[2] = gt_fpu_sub(particle->pos[2], view->origin[2]);
    distance2 = gt_vfpu_extra_dot3(delta, delta);
    div0 = gt_fpu_div(gt_fpu_from_bits(0x4702c753u), denominator);
    div1 = gt_fpu_div(gt_fpu_from_bits(0x471beda4u), denominator);
    div2 = gt_fpu_div(gt_fpu_from_bits(0x4730442eu), denominator);
    exp0 = gt_vexp2(div0);
    exp1 = gt_vexp2(div1);
    exp2 = gt_vexp2(div2);
    sub0 = gt_fpu_sub(exp0, 1.0f);
    sub1 = gt_fpu_sub(exp1, 1.0f);
    sub2 = gt_fpu_sub(exp2, 1.0f);
    c0 = gt_fpu_mul(gt_fpu_from_bits(0x59682a88u), scale);
    c1 = gt_fpu_mul(gt_fpu_from_bits(0x5a0b8105u), scale);
    c2 = gt_fpu_mul(gt_fpu_from_bits(0x5a8115f2u), scale);
    out[0] = gt_fpu_div(gt_fpu_div(c0, sub0), distance2);
    out[1] = gt_fpu_div(gt_fpu_div(c1, sub1), distance2);
    out[2] = gt_fpu_div(gt_fpu_div(c2, sub2), distance2);
}
#endif

void vfpu_particle_batch_000f42d0(GtVfpuExtraParticle *particle, GtVfpuExtraView *view)
{
    float ratios[3];
    float half = gt_fpu_mul(particle->half_bounce, 0.5f);
    float square = gt_fpu_mul(half, half);
    float scale = gt_fpu_mul(square, 500.0f);
    float blue_clamped;
    float limit = 1.0f;
    float cap = 0.7f;
    float alpha_scale = 255.0f;
    float two31 = gt_fpu_from_bits(0x4f000000u);
    u8 count;
    u32 color;
    u32 total;
    u32 red;
    u32 green;
    u32 blue;
    u32 *base;
    u32 *cursor;
    u32 ring_index;
    u32 i;

    gt_vfpu_extra_particle_ratios(particle, view, scale, ratios);
    FUN_000f24d4(limit, ratios);
    blue_clamped = ratios[2];
    if (cap < blue_clamped) {
        ratios[2] = cap;
    }
    count = particle->ring_count;
    if (count == 0u) {
#if defined(__mips__)
        u32 scale_bits = gt_fpu_bits(scale);
        u32 blue_bits = gt_fpu_bits(blue_clamped);
        __asm__ volatile(
            "move $v0, %0\n\t"
            "move $v1, %1\n\t"
            "mtc1 %2, $f0\n\t"
            : : "r"(scale_bits), "r"(0x3f800000u), "r"(blue_bits) : "v0", "v1", "f0", "memory");
#endif
        return;
    }
    total = (u32)count + 1u;
    base = (u32 *)FUN_003510e0((s32)(total * 16u));
    red = (u32)gt_fpu_trunc_w(gt_fpu_mul(ratios[0], 255.0f));
    green = (u32)gt_fpu_trunc_w(gt_fpu_mul(ratios[1], 255.0f));
    blue = (u32)gt_fpu_trunc_w(gt_fpu_mul(ratios[2], 255.0f));
    color = (blue << 16) | (green << 8) | red;
    ring_index = particle->ring_index;
    cursor = base;
    for (i = 0u; ((s32) i) < ((s32) count); ++i) {
        GtVfpuExtraRingEntry *entry = &particle->ring[ring_index];
        float alpha = gt_fpu_cvt_s_w((s32)entry->value);
        float transformed[4];
        float scaled_alpha;
        u32 alpha_int;

        alpha = gt_fpu_mul(alpha, gt_fpu_from_bits(0x39800000u));
        if (alpha > 1.0f) {
            alpha = 1.0f;
        } else if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        if (i != 0u) {
            scaled_alpha = gt_fpu_mul(alpha, alpha_scale);
        } else {
            scaled_alpha = 0.0f;
        }
        FUN_000f4804(transformed, entry->p, view);
        if (scaled_alpha >= two31) {
            s32 truncated = gt_fpu_trunc_w(gt_fpu_sub(scaled_alpha, two31));
            alpha_int = ((u32)truncated) | 0x80000000u;
        } else {
            alpha_int = (u32)gt_fpu_trunc_w(scaled_alpha);
        }
        cursor[0] = color | (alpha_int << 24);
        cursor[1] = gt_fpu_bits(transformed[0]);
        cursor[2] = gt_fpu_bits(transformed[1]);
        cursor[3] = gt_fpu_bits(transformed[2]);
        cursor += 4;
        ++ring_index;
        if (((s32) ring_index) >= 6) {
            ring_index = 0u;
        }
    }
    FUN_000f4688(particle->transformed, particle->pos, view);
    particle->color24 = color | 0x66000000u;
    cursor[0] = color | 0xff000000u;
    cursor[1] = gt_fpu_bits(particle->transformed[0]);
    cursor[2] = gt_fpu_bits(particle->transformed[1]);
    cursor[3] = gt_fpu_bits(particle->transformed[2]);
    FUN_003515f8(base);
    FUN_003516a0(0u, 0u, 0x103u, 0u, 3u, 0u);
    FUN_00351588(2u, total);
}
