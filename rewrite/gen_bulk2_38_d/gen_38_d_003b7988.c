/* GT PSP EBOOT 0x003b7988 - leaf helper */
#include "gen_bulk2_38_d.h"

u32 gen_38_d_003b7988(GenObj_38_d_arg0_32ac30 *value, s32 value2, GenObj_38_d_arg2_33a2f0 *object3)
{
  u16 word;
  GenObj_38_d_003b7988_tmp *entry;
  void *handle;
  u32 word2;
  GenObj_38_d_003b7988_ptr *entry2;
  entry2 = ((void *) GT_LOAD_P(GenObj_38_d_003b7988_ptr, value->f_4)) + (value2 * 4);
  entry = gen_callee_002ffbb4(GT_LOAD_P(GenObj_38_d_003b7988_tmp, value->f_1c), (s32) entry2->f_0);
  word = entry2->f_2;
  handle = ((void *) entry) + 0xb0;
  if ((entry->f_e2 & 1) == 0)
  {
    handle = 0;
  }
  GT_STORE_P(object3->f_14 , ((void *) entry) + 0x50);
  object3->f_0 = (s16) (((s32) (((u32) word) << 0x11)) >> 0x11);
  GT_STORE_P(object3->f_8 , ((void *) entry) + 0x20);
  GT_STORE_P(object3->f_c , handle);
  GT_STORE_P(object3->f_10 , ((void *) entry) + 0x38);
  object3->f_2 = 0;
  GT_STORE_P(object3->f_4 , entry);
  word2 = 0;
  if (((entry->f_e2 & 4) == 0) || ((entry2->f_2 & 0x8000U) != 0))
  {
    word2 = 1;
  }
  return word2;
}
