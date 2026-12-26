/* GT PSP EBOOT 0x000c1bf0 - ADLN track block traversal and entry projection */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "r2_rem_ops.h"

u32 r2_rem_000c1bf0_op(R2RemC1bf0Self *self, R2RemC1bf0Adln *adln, R2RemC1bf0RayCtx *ray_ctx, R2RemC1bf0Provider *provider)
{
    float frame_time = self->height_8;
    float half_time;
    u32 result = 0u;
    s32 mode_idx;

    if (adln == (R2RemC1bf0Adln *)0 || adln->magic_0 != 0x4e4c4441u) {
        return 0u;
    }

    r2_ext_000c35c4(adln, adln);
    half_time = frame_time * 0.5f;
    self->slot_count_c = adln->slot_count_14;
    GT_STORE_P(self->slots_10 , GT_LOAD_P(GT_PTR32(R2RemC1bf0Block), adln->slots_18));

    for (mode_idx = 0; mode_idx < 10; ++mode_idx) {
        u32 mode = r2_data_004d91ac[mode_idx];
        R2RemC1bf0Block *block = r2_ext_000c144c(self, (s32)mode);
        s32 count;
        s32 track;
        float prev_dist = 0.0f;
        float prev_x = 0.0f;
        float prev_z = 0.0f;
        float spacing = 1000.0f;
        s32 wrapped = 0;
        s32 descending = 0;
        s32 i;

        if (block == (R2RemC1bf0Block *)0) {
            continue;
        }
        count = block->count_0;
        if (count <= 0) {
            GT_STORE_P(GT_LOAD_P(GT_PTR32(R2RemC1bf0Block), self->slots_10)[mode], (R2RemC1bf0Block *)0);
            continue;
        }

        track = (mode == 4u);
        for (i = 0; i < count; ++i) {
            R2RemC1bf0Entry *entry = &block->entries[i];
            float x = entry->x_4;
            float z = entry->y_8;
            float ref_x = x;
            float ref_z = z;
            u32 stored_a;
            u32 stored_b;
            u32 unused_out = 0u;
            R2RemC1bf0Query query;
            float res_z;
            float res_f1;
            float res_f2;
            u32 res_kind;
            u32 res_code;
            float distance;

            if (i > 0) {
                float dx = x - prev_x;
                float dz = z - prev_z;
                float step_dist = r2_ext_00345d7c(dx * dx + dz * dz);
                float reach = spacing + (step_dist * 0.1f + 1.0f);
                R2RemC1bf0Pair pair;
                u32 miss = 0u;
                float ans;
                s32 whole;

                pair.word_0 = 0xffffffffu;
                pair.word_1 = 0xffffffffu;
                ans = r2_ext_000c1834(x, z, reach, ray_ctx, &pair, &miss);
                whole = (s32)ans;
                if (miss != 0u) {
                    ans = r2_ext_000c1834(x, z, reach + 100.0f, ray_ctx, &pair, &miss);
                    whole = (s32)ans;
                    if (miss != 0u) {
                        whole = (s32)(spacing + 3.0f);
                    }
                }
                spacing = (float)(whole + 2);
            }

            stored_a = entry->word_38;
            stored_b = entry->word_3c;
            if (entry->state_0 != 0u) {
                entry->state_0 = (entry->scale_18 > 0.0f) ? 1u : 2u;
            }

            if (provider != (R2RemC1bf0Provider *)0 && track && i >= 3 && i <= count - 4) {
                s32 total = GT_LOAD_FN(GtFn_R2RemC1bf0ProviderVt_count, GT_LOAD_P(R2RemC1bf0ProviderVt, provider->vtable)->count)(provider);
                if (total > 0) {
                    float best = 100000.0f;
                    s32 best_idx = -1;
                    s32 cand;
                    R2RemC1bf0Point pt;

                    for (cand = 0; cand < total; ++cand) {
                        if (GT_LOAD_FN(GtFn_R2RemC1bf0ProviderVt_resolve, GT_LOAD_P(R2RemC1bf0ProviderVt, provider->vtable)->resolve)(provider, cand, &pt) != 0) {
                            float rx = pt.x - x;
                            float rz = -pt.y - z;
                            float d = r2_ext_00345d7c(rx * rx + rz * rz);
                            if (d <= 5.0f && (d < best || best_idx == -1)) {
                                best = d;
                                best_idx = cand;
                            }
                        }
                    }
                    if (best_idx != -1) {
                        float ang;

                        GT_LOAD_FN(GtFn_R2RemC1bf0ProviderVt_resolve, GT_LOAD_P(R2RemC1bf0ProviderVt, provider->vtable)->resolve)(provider, best_idx, &pt);
                        ref_x = pt.x;
                        entry->x_4 = ref_x;
                        ref_z = -pt.y;
                        entry->y_8 = ref_z;
                        ang = pt.angle + 3.1415927f;
                        entry->angle_24 = r2_ext_0013854c(&ang);
                    }
                }
            }

            query.word_0 = stored_a;
            query.word_4 = stored_b;
            query.x = ref_x;
            query.time = spacing;
            query.neg_y = -ref_z;
            entry->metric_14 = GT_LOAD_FN(GtFn_R2RemC1bf0TargetVt_query, GT_LOAD_P(R2RemC1bf0TargetVt, GT_LOAD_P(R2RemC1bf0Target, self->target_4)->vtable)->query)(GT_LOAD_P(R2RemC1bf0Target, self->target_4), &query);
            entry->z_c = 0.0f;
            entry->f_1c = 0.0f;
            entry->f_20 = 0.0f;
            entry->byte_12 = 0u;
            entry->byte_13 = 0u;

            if (r2_ext_000c18f0(entry->x_4, entry->y_8, spacing, entry->angle_24,
                                ray_ctx, &res_z, &res_f1, &res_f2,
                                &res_kind, &res_code, &unused_out,
                                0, stored_a, stored_b) != 0u) {
                spacing = res_z;
                entry->z_c = res_z;
                entry->f_1c = res_f1;
                entry->f_20 = res_f2;
                entry->byte_12 = (u8)res_kind;
                entry->byte_13 = (u8)res_code;
            }

            distance = entry->metric_14;
            if (track) {
                if (distance < half_time) {
                    distance = frame_time + distance;
                    wrapped = 1;
                    entry->metric_14 = distance;
                } else if (wrapped) {
                    distance = frame_time + distance;
                    entry->metric_14 = distance;
                }
            }
            if (distance <= prev_dist) {
                descending = 1;
            }
            prev_x = x;
            prev_z = z;
            prev_dist = distance;
        }

        for (i = 0; i < count; ++i) {
            R2RemC1bf0Entry *entry = &block->entries[i];
            s32 next_i = (i < count - 1) ? (i + 1) : 0;
            R2RemC1bf0Entry *next = &block->entries[next_i];
            float dx = next->x_4 - entry->x_4;
            float dz = next->y_8 - entry->y_8;
            float length;
            float rise;
            u8 kind = entry->state_0;

            entry->flags_28[0] = 0u;
            entry->flags_28[1] = 0u;
            entry->flags_28[2] = 0u;
            entry->flags_28[3] = 0u;
            length = r2_ext_00345d7c(dx * dx + dz * dz);
            entry->dist_2c = length;
            if ((u8)(kind - 1u) < 2u) {
                float slope = entry->scale_18;
                float other = next->angle_24;
                float own = entry->angle_24;
                float turn;

                if (slope < 0.0f) {
                    slope = -slope;
                }
                if (kind == 1u) {
                    if (other < own) {
                        own -= 6.2831855f;
                    }
                    turn = other - own;
                } else {
                    if (own < other) {
                        other -= 6.2831855f;
                    }
                    turn = other - own;
                }
                if (turn < 0.0f) {
                    turn = -turn;
                }
                entry->dist_2c = slope * turn;
            }
            rise = next->z_c - entry->z_c;
            entry->dz_30 = rise;
            if (0.0f < entry->dist_2c) {
                entry->slope_34 = r2_ext_00346430(rise, entry->dist_2c);
            }
        }

        for (i = 0; i < count; ++i) {
            s32 prev_i = (i > 0) ? (i - 1) : (count - 1);
            if (block->entries[i].slope_34 - block->entries[prev_i].slope_34 < -0.017453292f) {
                block->entries[i].flags_28[0] = 1u;
            }
        }

        if (descending && ((mode - 1u) < 2u || mode == 7u)) {
            GT_STORE_P(GT_LOAD_P(GT_PTR32(R2RemC1bf0Block), self->slots_10)[mode], (R2RemC1bf0Block *)0);
        }
        if (mode == 6u) {
            result = 1u;
        }
    }

    return result;
}
