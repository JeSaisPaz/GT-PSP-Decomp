/* Ray query over a complete binary space partition, shared by the course (0x000FE120) and object (0x00100530)
 * collision meshes. A node byte holds the split axis (bits 6-7) and the plane as (n + 0.5) / 64 of the node's box
 * (bits 0-5); a node of depth d has its lower child at node + 1 and its upper child at node + (1 << d). */
#ifndef GT_RAY_TREE_H
#define GT_RAY_TREE_H

#include "gt_types.h"
#include "gt_fpu.h"

typedef struct GtRayTreeEntry {
    float t_near;
    float t_far;
    u32 node;
    u32 leaf;
    s32 depth;
    float lo[3];
    float hi[3];
} GtRayTreeEntry;

typedef u32 (*GtRayTreeLeafFn)(void *mesh, float *hit, void *start, void *end, u32 leaf);

/* box: lower corner, upper corner; ray: origin, direction. Returns 1 at the first leaf (near to far) that reports a hit. */
static __inline__ __attribute__((unused)) u32 gt_ray_tree_walk(const u8 *nodes, s32 depth, const float *box, const float *ray,
                                                              float t_near, float t_far, GtRayTreeLeafFn leaf_fn, void *mesh, float *hit)
{
    GtRayTreeEntry stack[32];
    GtRayTreeEntry cur;
    float start[3];
    float end[3];
    s32 count = 1;
    s32 i;

    stack[0].t_near = t_near;
    stack[0].t_far = t_far;
    stack[0].node = 0;
    stack[0].leaf = 0;
    stack[0].depth = depth;
    for (i = 0; i < 3; i++) {
        stack[0].lo[i] = box[i];
        stack[0].hi[i] = box[i + 3];
    }
    do {
        cur = stack[--count];
        while (cur.depth >= 0) {
            u32 split = nodes[cur.node];
            u32 axis = split >> 6;
            float part = gt_fpu_mul(gt_fpu_add((float) (split & 0x3f), 0.5f), 0.015625f);
            float plane = gt_fpu_add(gt_fpu_mul(gt_fpu_sub(1.0f, part), cur.lo[axis]), gt_fpu_mul(part, cur.hi[axis]));
            float dist = gt_fpu_sub(plane, ray[axis]);
            float dir = ray[axis + 3];
            u32 below = 0.0f < dist;
            u32 lower = cur.node + 1;
            u32 upper = cur.node + ((u32) 1 << (cur.depth & 0x1f));
            u32 near_leaf = cur.leaf * 2 + !below;
            u32 far_leaf = cur.leaf * 2 + below;
            float t;

            if (dir == 0.0f)
                t = dist < 0.0f ? -3.4028235e+38f : 3.4028235e+38f;
            else
                t = gt_fpu_div(dist, dir);
            cur.depth--;
            if (cur.t_far < t || t < 0.0f) {
                cur.node = below ? lower : upper;
                cur.leaf = near_leaf;
                (below ? cur.hi : cur.lo)[axis] = plane;
            } else if (t < cur.t_near) {
                cur.node = below ? upper : lower;
                cur.leaf = far_leaf;
                (below ? cur.lo : cur.hi)[axis] = plane;
            } else {
                GtRayTreeEntry *far = &stack[count++];

                *far = cur;
                far->t_near = t;
                far->node = below ? upper : lower;
                far->leaf = far_leaf;
                (below ? far->lo : far->hi)[axis] = plane;
                cur.t_far = t;
                cur.node = below ? lower : upper;
                cur.leaf = near_leaf;
                (below ? cur.hi : cur.lo)[axis] = plane;
            }
        }
        for (i = 0; i < 3; i++) {
            start[i] = gt_fpu_add(ray[i], gt_fpu_mul(cur.t_near, ray[i + 3]));
            end[i] = gt_fpu_add(ray[i], gt_fpu_mul(cur.t_far, ray[i + 3]));
        }
        if (leaf_fn(mesh, hit, start, end, cur.leaf) != 0)
            return 1;
    } while (count > 0);
    return 0;
}

#endif
