/* GT PSP EBOOT 0x003a627c - leaf helper */
#include "gen_bulk2_38_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_38_retry_003a627c(GenVtObj_38_retry_004bd9ec *object)
{
  GenFrame_003a627c frame;
  volatile u8 gt_stack_pad[16];
  (void) gt_stack_pad[0];
  GenVtObj_38_retry_004bd9ec *entry;
  s32 offset;
  GT_STORE_P(object->f_0_ptr1 , gen_tbl_004bd9b0);
  GT_STORE_P(object->f_8 , gen_tbl_004bd9ec);
  if ((((void *) object) != ((u32 *) 0xffffffe4)) && ((entry = ((void *) object) + 0x34, (((void *) object) + 0x1c) != (((void *) object) + 0x40))))
  {
    offset = 3;
    do
    {
      gen_callee_2678ff_003a4d90(entry->f_0, entry->f_4, frame.f_2f);
      if (entry->f_0 != 0)
      {
        gen_callee_8940b3_00331254(entry->f_0);
      }
      offset = offset + (-1);
      entry = ((void *) entry) + (-12);
    }
    while (offset != 0);
  }
  GT_STORE_P(object->f_0_ptr1 , gen_tbl_004bd950);
  GT_STORE_P(object->f_8 , gen_tbl_004bd98c);
  gen_callee_08906a_0038a594(object->f_c, object->f_10, &frame.f_30);
  if (object->f_c != 0)
  {
    gen_callee_9c76c8_00331254((s32) ((__INTPTR_TYPE__) object->f_c));
  }
  GT_STORE_P(object->f_0_ptr1 , gen_tbl_004bb518);
  GT_STORE_P(object->f_8 , gen_tbl_004bb578);
  return;
}
