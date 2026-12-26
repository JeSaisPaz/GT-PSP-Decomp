/* GT PSP EBOOT 0x003a4e68 - tear down three embedded slots and release the secondary object */
#include "gen_bulk2_38_retry.h"

typedef struct {
    u8 marker;
    u8 scratch[15];
} CleanupFrame_003a4e68;

u32 gen_38_retry_003a4e68(GenVtObj_38_retry_004bd9ec *object)
{
  CleanupFrame_003a4e68 frame;
  GenVtObj_38_retry_004bd9ec *slot;
  s32 remaining;

  GT_STORE_P(object->f_0_ptr1 , gen_tbl_004bd9b0);
  GT_STORE_P(object->f_8 , gen_tbl_004bd9ec);
  if ((((void *)object) != ((u32 *)0xffffffe4)) &&
      ((slot = (void *)((u8 *)object + 0x34), ((u8 *)object + 0x1c) != ((u8 *)object + 0x40))))
  {
    remaining = 3;
    do
    {
      gen_callee_2678ff_003a4d90(slot->f_0, slot->f_4, frame.scratch);
      if (slot->f_0 != 0)
      {
        gen_callee_8940b3_00331254(slot->f_0);
      }
      remaining = remaining - 1;
      slot = (void *)((u8 *)slot - 12);
    }
    while (remaining != 0);
  }
  GT_STORE_P(object->f_0_ptr1 , gen_tbl_004bd950);
  GT_STORE_P(object->f_8 , gen_tbl_004bd98c);
  gen_callee_08906a_0038a594(object->f_c, object->f_10, &frame.marker);
  if (object->f_c != 0)
  {
    gen_callee_9c76c8_00331254((s32) ((__INTPTR_TYPE__) object->f_c));
  }
  GT_STORE_P(object->f_8 , gen_tbl_004bb578);
  GT_STORE_P(object->f_0_ptr1 , gen_tbl_004bb518);
  return gen_callee_b738e8_00360654(object);
}
