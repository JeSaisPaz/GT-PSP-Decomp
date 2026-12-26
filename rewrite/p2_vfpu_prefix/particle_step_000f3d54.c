/* GT PSP EBOOT 0x000f3d54 - particle integration, spawn ring and collision flags */
#include "p2_vfpu_prefix.h"

void particle_step_000f3d54(float step, GtParticle *p, GtParticleEmitter *em)
{
    float exponent;
    float decay;
    float dust;
    float position;
    float tick;
    u32 flags;

    p->age = gt_fpu_add(p->age, step);
    exponent = gt_fpu_mul(gt_fpu_mul(step, p->rate_log2), gt_fpu_from_bits(0x3FB8AA3Bu));
    decay = gt_fpu_mul(step, p->state_decay);
    dust = gt_fpu_mul(p->state_decay, gt_fpu_from_bits(0x3F83D70Au));
    position = gt_fpu_sub(p->position_value, em->f10);
    tick = gt_fpu_sub(1.0f, decay);
    p->state_decay = dust;
    position = gt_fpu_mul(position, gt_vfpu_exp2_scalar(exponent));
    p->position_value = gt_fpu_add(em->f10, position);
    if (tick < gt_fpu_from_bits(0x3C23D70Au)) {
        tick = gt_fpu_from_bits(0x3C23D70Au);
    }

    {
        u32 count = p->ring_count;
        u32 index = p->ring_index;
        u32 i;
        int resting = 0;
        for (i = 0; ((s32) i) < ((s32) count); ++i) {
            GtParticleRingEntry *entry = &p->ring[index];
            float value = gt_fpu_sub(
                gt_fpu_mul(tick, gt_fpu_mul((float)entry->value, gt_fpu_from_bits(0x39800000u))),
                gt_fpu_from_bits(0x3CA3D70Au));
            float scaled = gt_fpu_mul(value, gt_fpu_from_bits(0x45800000u));
            u32 converted = gt_vfpu_trunc_u32(scaled);
            if (gt_fpu_from_bits(0x4F000000u) <= scaled) {
                converted = gt_vfpu_trunc_u32(gt_fpu_sub(scaled, gt_fpu_from_bits(0x4F000000u))) |
                            0x80000000u;
            }
            entry->value = (s16)(u16)(converted & 0xffffu);
            if (value <= 0.0f) {
                if (resting == 0) {
                    resting = 1;
                } else {
                    FUN_000f3528(p, 6);
                }
            } else {
                resting = 0;
            }
            index++;
            if (((s32) index) >= 6) {
                index = 0u;
            }
        }
    }

    flags = p->flags;
    if ((flags & 0x800u) != 0u) {
        FUN_000f2f04(tick, p, p->one_shot_vec, 0u);
        flags = p->flags & ~0x800u;
        p->flags = flags;
    }

    if ((flags & 0x400u) != 0u) {
        float facing = gt_fpu_add(
            gt_fpu_add(gt_fpu_mul(p->pos[0], p->plane[0]), gt_fpu_mul(p->pos[1], p->plane[1])),
            gt_fpu_add(gt_fpu_mul(p->pos[2], p->plane[2]), p->plane[3]));
        if (facing < 0.0f) {
            p->pos[1] = FUN_000f27c0(p->pos[0], p->pos[2], p->plane);
            flags = p->flags;
        }
        flags &= ~0x400u;
        p->flags = flags;
    } else {
        float kept_z = p->inner[2];
        float pos_copy[4];
        float inner_copy[3];
        float cut = 0.0f;
        float zero_vec[3];
        int i;

        for (i = 0; ((s32) i) < 4; ++i) {
            pos_copy[i] = p->pos[i];
        }
        for (i = 0; ((s32) i) < 3; ++i) {
            inner_copy[i] = p->inner[i];
        }
        zero_vec[0] = 0.0f;
        zero_vec[1] = 0.0f;
        zero_vec[2] = 0.0f;

        if ((flags & 0x200u) != 0u) {
            u32 bounced = FUN_000f2c78(gt_fpu_from_bits(0x3E19999Au), step, p->inner,
                                       zero_vec, &p->ratio_den, em, p->plane);
            FUN_000f2804(step, p, p->inner);
            p->pos[1] = gt_fpu_add(FUN_000f27c0(p->pos[0], p->pos[2], p->plane),
                                   gt_fpu_mul(p->half_bounce, 0.5f));
            if (bounced != 0u) {
                p->flags &= ~0x100u;
            }
        } else {
            float source_height = em->f4;
            float ratio = gt_fpu_div(source_height, p->ratio_den);
            float seed = gt_fpu_mul(p->seed_base, source_height);
            float spread = gt_fpu_mul(em->f0, gt_fpu_sub(1.0f, ratio));

            FUN_000f2a74(seed, spread, step, p->inner);
            FUN_000f2804(step, p, p->inner);
            if (FUN_000f3b48(p, pos_copy, p->plane) != 0u) {
                if (FUN_000f2678(p->plane, pos_copy, p->inner, &cut) == 0u) {
                    cut = 0.0f;
                }
                if (cut < 0.0f) {
                    cut = 0.0f;
                }
                if (step < cut) {
                    cut = step;
                }
                p->pos[2] = pos_copy[2];
                p->pos[3] = pos_copy[3];
                p->pos[0] = pos_copy[0];
                step = gt_fpu_sub(step, cut);
                p->pos[1] = pos_copy[1];
                FUN_000f2804(cut, p, p->inner);
                p->inner[0] = inner_copy[0];
                p->inner[1] = inner_copy[1];
                p->inner[2] = kept_z;
                FUN_000f2a74(seed, spread, cut, p->inner);
                FUN_000f26f8(p->plane, p->inner);
                if (FUN_000f37f4(gt_fpu_from_bits(0x3F666666u), gt_fpu_from_bits(0x3F333333u),
                                 gt_fpu_from_bits(0x3E800000u), p->inner) != 0u) {
                    p->flags |= 0x200u;
                }
                FUN_000f2a74(seed, spread, step, p->inner);
                FUN_000f2804(step, p, p->inner);
                {
                    u32 hit = FUN_000f3b48(p, pos_copy, p->plane);
                    flags = p->flags;
                    if (hit != 0u) {
                        flags |= 0x200u;
                        p->flags = flags;
                    }
                    if ((flags & 0x200u) != 0u) {
                        p->pos[1] = gt_fpu_add(FUN_000f27c0(p->pos[0], p->pos[2], p->plane),
                                               gt_fpu_mul(p->half_bounce, 0.5f));
                    }
                }
            }
        }
    }

    if (p->state_life < p->age) {
        p->flags &= ~0x100u;
    }
}
