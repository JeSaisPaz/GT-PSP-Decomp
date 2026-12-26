/* GT PSP EBOOT 0x003424e0 - look up an identifier in a linked list while holding the object lock */
#include "gen_bulk2_33_a_nt.h"

u32 gen_33_a_nt_003424e0(GenObj_33_a_nt_arg0_cb39a0 *object, s32 identifier)
{
  GenObj_33_a_nt_003424e0_ptr *node;
  GenObj_33_a_nt_003424e0_ptr2 *item;
  u8 matched_value;

  GT_LOAD_FN(GenVfn_003424e0_1, GT_LOAD_P(GenVt_003424e0_object, object->f_0)->f_14)(object, gt_ptr_from_u32(identifier));
  node = GT_LOAD_P(GenObj_33_a_nt_003424e0_ptr, object->f_30);
  if (node == 0)
  {
    matched_value = 0;
  }
  else
  {
    item = GT_LOAD_P(GenObj_33_a_nt_003424e0_ptr2, node->f_0);
    while (identifier != item->f_0)
    {
      node = GT_LOAD_P(GenObj_33_a_nt_003424e0_ptr, node->f_8);
      if (node == 0)
      {
        matched_value = 0;
        goto release_lock;
      }
      item = GT_LOAD_P(GenObj_33_a_nt_003424e0_ptr2, node->f_0);
    }
    matched_value = item->f_32;
  }
release_lock:
  GT_LOAD_FN(GenVfn_003424e0_2, GT_LOAD_P(GenVt_003424e0_object, object->f_0)->f_18)(object);
  return (u8) (matched_value);
}
