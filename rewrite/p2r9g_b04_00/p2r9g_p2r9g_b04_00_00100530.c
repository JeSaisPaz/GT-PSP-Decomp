/* GT PSP EBOOT 0x00100530 - first hit of a ray (origin, direction) in a collision mesh */
#include "p2r9g_b04_00.h"
#include "../include/ray_tree.h"
u32 p2r9g_p2r9g_b04_00_00100530(Arg0Object_7f6ea0 *value, void *value2, Arg2Object_d0ad12 *object3, Arg2Object_d0ad12 *object4)
{
  float t_near;
  float t_far;
  if (FUN_00104260(object3, object4, &t_near, &t_far) != 0)
  {
    if (t_near < 0.0f)
    {
      t_near = 0.0f;
    }
    return gt_ray_tree_walk(GT_LOAD_P(void, value->voidptr_80), value->u16_4c - 1, (const float *) object3, (const float *) object4, t_near, t_far, FUN_000ffb30, value, value2);
  }
  return 0;
}
