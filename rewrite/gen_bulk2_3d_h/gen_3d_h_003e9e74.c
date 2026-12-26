/* GT PSP EBOOT 0x003e9e74 - walk a resource list, allocate entries for matches and remove them */
#include "gen_bulk2_3d_h.h"

void gen_3d_h_003e9e74(GenObj_3d_h_arg0_57dd0b *object, u32 key, u32 parameter)
{
  GenObj_3d_h_003e9e74_ptr2 *node;
  GenObj_3d_h_003e9e74_ptr2 *next_node;
  void *match;
  void *allocation;

  if ((void *)GT_LOAD_P(GenObj_3d_h_003e9e74_ptr2, object->f_0) != (void *)object)
  {
    node = GT_LOAD_P(GenObj_3d_h_003e9e74_ptr2, object->f_0);
    do
    {
      next_node = GT_LOAD_P(void, node->f_0);
      match = gen_callee_001f96e0(key, GT_LOAD_P(void, node->f_8));
      if (match != 0)
      {
        allocation = gen_callee_00257c20(0xc, 4);
        if (gt_u32_from_ptr(allocation) + 8u != 0u)
        {
          gen_callee_001f9ac8((u8 *)allocation + 8, &node->f_8);
        }
        gen_callee_00358078(allocation, parameter);
        gen_callee_003e9e24(object, node);
      }
      node = (void *)next_node;
    }
    while ((void *)object != (void *)next_node);
  }
  return;
}
