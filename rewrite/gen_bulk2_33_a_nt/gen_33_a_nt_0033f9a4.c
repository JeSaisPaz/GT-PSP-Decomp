/* GT PSP EBOOT 0x0033f9a4 - find the highest-priority linked-list entry and update when it matches */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_0033f9a4(GenObj_33_a_nt_arg0_17d248 *object)
{
  GenObj_33_a_nt_0033f9a4_ptr *node;
  GenObj_33_a_nt_0033f9a4_ptr2 *item;
  u32 active_id;
  u16 best_score;
  u32 selected_id;

  selected_id = 0;
  node = gen_callee2_0033b3c8((u8 *)object + 0x8dc);
  if (node != 0)
  {
    best_score = 0;
    selected_id = 0;
    item = GT_LOAD_P(GenObj_33_a_nt_0033f9a4_ptr2, node->f_0);
    while (1)
    {
      node = GT_LOAD_P(GenObj_33_a_nt_0033f9a4_ptr, node->f_8);
      if (best_score < item->f_2)
      {
        selected_id = (u32)item->f_0;
        best_score = item->f_2;
      }
      if (node == 0)
      {
        break;
      }
      item = GT_LOAD_P(GenObj_33_a_nt_0033f9a4_ptr2, node->f_0);
    }
  }
  active_id = GT_LOAD_FN(GenVfn_0033f9a4_1, GT_LOAD_P(GenVt_0033f9a4_object, object->f_0)->f_90)(object);
  if (active_id == selected_id)
  {
    gen_callee_0033f7c0(object);
    return;
  }
  return;
}
