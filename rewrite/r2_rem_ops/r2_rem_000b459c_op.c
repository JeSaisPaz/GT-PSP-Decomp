/* GT PSP EBOOT 0x000b459c - emit candidate path edges from a road node */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "r2_rem_ops.h"

static u16 b459c_angle(const R2RemRoadPoint *target, const R2RemRoadPoint *origin)
{
    float delta[2];

    delta[0] = target->x - origin->x;
    delta[1] = target->y - origin->y;
    return (u16)r2_ext_000b1e24(delta);
}

static void b459c_group_middle(const R2RemRoadBlock *block, float *mx, float *my)
{
    u32 mid = ((u32)block->point_count) >> 1;

    *my = (block->points[0].y + block->points[mid].y) * 0.5f;
    *mx = (block->points[0].x + block->points[mid].x) * 0.5f;
}

static s32 b459c_in_bounds(const R2RemRoadPoint *node, float floor_y, float low_x, float high_x)
{
    return (floor_y < node->y) && (low_x <= node->x) && (node->x <= high_x);
}

void r2_rem_000b459c_op(R2RemPointRef *p_ref, R2RemPointRef *p_prev, R2RemPointRef *p_other, R2RemB459Ctx *ctx, R2RemEventVec *events)
{
    R2RemPointRef from_key;
    R2RemPointRef to_key;
    R2RemRoadPoint *from_node;
    R2RemRoadPoint *to_node;
    u8 group0;
    float low_x;
    float high_x;

    from_key = *p_ref;
    from_node = r2_ext_000b2698(ctx, &from_key);
    to_key = *p_other;
    to_node = r2_ext_000b2698(ctx, &to_key);
    group0 = p_ref->block_0;

    if (r2_ext_000b29ac(ctx, from_node, to_node) == 0) {
        R2RemPointRef q_to;
        R2RemPointRef q_from;
        R2RemRoadPoint *target;
        R2RemRoadPoint *origin;
        R2RemEvent ev;

        q_to = *p_other;
        if (group0 != 0xffu) {
            R2RemPointRef chk_key = q_to;
            R2RemRoadPoint *chk_node = r2_ext_000b2698(ctx, &chk_key);
            if (r2_ext_000b2c1c(ctx, p_prev, p_ref, chk_node) == 0) {
                return;
            }
        }
        target = r2_ext_000b2698(ctx, &q_to);
        q_from = *p_ref;
        origin = r2_ext_000b2698(ctx, &q_from);
        ev.code_0 = 0xffu;
        ev.index_1 = 1u;
        ev.angle_2 = b459c_angle(target, origin);
        r2_ext_003b1d50(events, &ev);
        return;
    }

    low_x = -0.1f - ctx->bound_84;
    high_x = ctx->bound_80 + 0.1f;

    if (group0 == 0xffu) {
        R2RemPointRef self_key = *p_ref;
        R2RemRoadPoint *self = r2_ext_000b2698(ctx, &self_key);
        float floor_y = self->y;
        s32 block_count = ctx->block_count_188;
        s32 g;

        for (g = 0; g < block_count; ++g) {
            const R2RemRoadBlock *block = &ctx->blocks[g];
            float mx;
            float my;
            float dx;
            float nx;
            float least;
            float most;
            s32 least_at;
            s32 most_at;
            u32 idx;

            b459c_group_middle(block, &mx, &my);
            nx = -(my - self->y);
            dx = mx - self->x;
            if (block->point_count == 0) {
                continue;
            }
            least = 1.0f;
            most = -1.0f;
            least_at = -1;
            most_at = -1;
            for (idx = 0; idx < (u32)block->point_count; ++idx) {
                R2RemPointRef key;
                R2RemRoadPoint *node;

                key.block_0 = (u8)g;
                key.index_1 = (u8)idx;
                key.value_2 = 0u;
                node = r2_ext_000b2698(ctx, &key);
                if (b459c_in_bounds(node, floor_y, low_x, high_x) &&
                    r2_ext_000b29ac(ctx, self, node) == 0) {
                    float across = nx * (node->x - self->x) + dx * (node->y - self->y);
                    if (across < least) {
                        least = across;
                        least_at = (s32)idx;
                    }
                    if (most < across) {
                        most = across;
                        most_at = (s32)idx;
                    }
                }
            }
            if (least_at != -1) {
                R2RemPointRef key;
                R2RemRoadPoint *node;
                s16 dir;
                s16 turn;

                key.block_0 = (u8)g;
                key.index_1 = (u8)least_at;
                key.value_2 = 0u;
                node = r2_ext_000b2698(ctx, &key);
                dir = (s16)b459c_angle(node, self);
                turn = (s16)(dir - (s16)p_ref->value_2);
                if (turn < 0x71c && turn > -0x71c) {
                    R2RemEvent ev;
                    ev.code_0 = (u8)g;
                    ev.index_1 = (u8)least_at;
                    ev.angle_2 = (u16)dir;
                    r2_ext_003b1d50(events, &ev);
                }
            }
            if (most_at != -1) {
                R2RemPointRef key;
                R2RemRoadPoint *node;
                s16 dir;
                s16 turn;

                key.block_0 = (u8)g;
                key.index_1 = (u8)most_at;
                key.value_2 = 0u;
                node = r2_ext_000b2698(ctx, &key);
                dir = (s16)b459c_angle(node, self);
                turn = (s16)(dir - (s16)p_ref->value_2);
                if (turn < 0x71c && turn > -0x71c) {
                    R2RemEvent ev;
                    ev.code_0 = (u8)g;
                    ev.index_1 = (u8)most_at;
                    ev.angle_2 = (u16)dir;
                    r2_ext_003b1d50(events, &ev);
                }
            }
        }
        return;
    }

    {
        R2RemPointRef self_key = *p_ref;
        R2RemRoadPoint *self = r2_ext_000b2698(ctx, &self_key);
        float floor_y = self->y;
        u32 block_count = (u32)ctx->block_count_188;
        u32 g;

        for (g = 0; g < block_count; ++g) {
            const R2RemRoadBlock *block = &ctx->blocks[g];

            if (g == (u32)p_ref->block_0) {
                u32 idx = p_ref->index_1;
                u32 prev_idx = (idx != 0u ? idx : (u32)block->point_count) - 1u;
                u32 now_idx;
                u32 next_idx;
                R2RemPointRef key;
                R2RemRoadPoint *before;
                R2RemRoadPoint *after;

                key.block_0 = (u8)g;
                key.index_1 = (u8)prev_idx;
                key.value_2 = 0u;
                before = r2_ext_000b2698(ctx, &key);
                if (b459c_in_bounds(before, floor_y, low_x, high_x) &&
                    r2_ext_000b2908(ctx, self, before, (s32)g) == 0 &&
                    r2_ext_000b2c1c(ctx, p_prev, p_ref, before) != 0) {
                    R2RemEvent ev;
                    ev.code_0 = (u8)g;
                    ev.index_1 = (u8)prev_idx;
                    ev.angle_2 = b459c_angle(before, self);
                    r2_ext_003b1d50(events, &ev);
                }

                now_idx = p_ref->index_1;
                next_idx = (now_idx == (u32)block->point_count - 1u) ? 0u : ((now_idx + 1u) & 0xffu);
                key.block_0 = (u8)g;
                key.index_1 = (u8)next_idx;
                key.value_2 = 0u;
                after = r2_ext_000b2698(ctx, &key);
                if (b459c_in_bounds(after, floor_y, low_x, high_x) &&
                    r2_ext_000b2908(ctx, self, after, (s32)g) == 0 &&
                    r2_ext_000b2c1c(ctx, p_prev, p_ref, after) != 0) {
                    R2RemEvent ev;
                    ev.code_0 = (u8)g;
                    ev.index_1 = (u8)next_idx;
                    ev.angle_2 = b459c_angle(after, self);
                    r2_ext_003b1d50(events, &ev);
                }
            } else {
                float mx;
                float my;
                float dx;
                float nx;
                float least;
                float most;
                s32 least_at;
                s32 most_at;
                u32 idx;

                b459c_group_middle(block, &mx, &my);
                nx = -(my - self->y);
                dx = mx - self->x;
                if (block->point_count == 0) {
                    continue;
                }
                least = 1.0f;
                most = -1.0f;
                least_at = -1;
                most_at = -1;
                for (idx = 0; idx < (u32)block->point_count; ++idx) {
                    R2RemPointRef key;
                    R2RemRoadPoint *node;

                    key.block_0 = (u8)g;
                    key.index_1 = (u8)idx;
                    key.value_2 = 0u;
                    node = r2_ext_000b2698(ctx, &key);
                    if (b459c_in_bounds(node, floor_y, low_x, high_x) &&
                        r2_ext_000b29ac(ctx, self, node) == 0 &&
                        r2_ext_000b2c1c(ctx, p_prev, p_ref, node) != 0) {
                        float across = nx * (node->x - self->x) + dx * (node->y - self->y);
                        if (across < least) {
                            least = across;
                            least_at = (s32)idx;
                        }
                        if (most < across) {
                            most = across;
                            most_at = (s32)idx;
                        }
                    }
                }
                if (least_at != -1) {
                    R2RemPointRef key;
                    R2RemRoadPoint *node;
                    R2RemEvent ev;

                    key.block_0 = (u8)g;
                    key.index_1 = (u8)least_at;
                    key.value_2 = 0u;
                    node = r2_ext_000b2698(ctx, &key);
                    ev.code_0 = (u8)g;
                    ev.index_1 = (u8)least_at;
                    ev.angle_2 = b459c_angle(node, self);
                    r2_ext_003b1d50(events, &ev);
                }
                if (most_at != -1) {
                    R2RemPointRef key;
                    R2RemRoadPoint *node;
                    R2RemEvent ev;

                    key.block_0 = (u8)g;
                    key.index_1 = (u8)most_at;
                    key.value_2 = 0u;
                    node = r2_ext_000b2698(ctx, &key);
                    ev.code_0 = (u8)g;
                    ev.index_1 = (u8)most_at;
                    ev.angle_2 = b459c_angle(node, self);
                    r2_ext_003b1d50(events, &ev);
                }
            }
        }
    }
}
