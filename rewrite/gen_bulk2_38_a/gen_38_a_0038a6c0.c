/* GT PSP EBOOT 0x0038a6c0 - search a node tree for the first matching address path */
#include "gen_bulk2_38_a.h"

void *gen_38_a_0038a6c0(GenObj_38_a_arg0_314f0e *object, GenObj_38_a_arg1_59fe14 *node, void *end, s32 base_offset)
{
  GenObj_38_a_arg1_59fe14 *terminator = (GenObj_38_a_arg1_59fe14 *)end;
  GenObj_38_a_0038a6c0_ptr *child_slot;
  s32 *offsets;
  void *found;

  if (node == terminator)
  {
    found = GT_LOAD_FN(GenVfn_0038a6c0_1, GT_LOAD_P(GenVt_0038a6c0_object, object->f_0)->f_c)(object, node, end, gt_ptr_from_u32(base_offset));
    return (void *)((u8 *)found + base_offset);
  }
  child_slot = GT_LOAD_P(GenObj_38_a_0038a6c0_ptr, node->f_4);
  if (child_slot == 0)
  {
    return 0;
  }
  found = GT_LOAD_P(void, child_slot->f_0);
  if (found == 0)
  {
    return 0;
  }
  offsets = GT_LOAD_P(void, node->f_8);
  while (1)
  {
    found = gen_38_a_0038a6c0(object, (GenObj_38_a_arg1_59fe14 *)found, terminator, *offsets + base_offset);
    child_slot = (void *)((u8 *)child_slot + 4);
    offsets = offsets + 1;
    if (found != 0)
    {
      return found;
    }
    found = GT_LOAD_P(void, child_slot->f_0);
    if (found == 0)
    {
      return 0;
    }
  }
}
