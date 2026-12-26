/* GT PSP EBOOT 0x000fe120 - first hit of a ray (origin, direction) in a collision mesh */
#include "p2r9g_b03_00.h"
#include "../include/ray_tree.h"
u32 p2r9g_p2r9g_b03_00_000fe120(Arg0Object_b1a41e *value, void *value2, Arg2Object_d0ad12 *object3, Arg2Object_d0ad12 *object4)
{
  float t_near;
  float t_far;
  if (FUN_00104260(object3, object4, &t_near, &t_far) != 0)
  {
    return gt_ray_tree_walk(GT_LOAD_P(void, value->voidptr_98), value->s32_94 - 1, (const float *) object3, (const float *) object4, t_near, t_far, FUN_000fd71c, value, value2);
  }
  return 0;
}
