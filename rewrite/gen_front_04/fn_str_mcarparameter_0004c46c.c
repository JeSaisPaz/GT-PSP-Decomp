/* GT PSP EBOOT 0x0004c46c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcarparameter_0004c46c(u8 *object, void *object2)
{
  (void) object2;
  GenFrame_0004c46c frame;
  void *handle;
  GenObj_front_04_0004c46c_tmp2 *entry;
  GenObj_front_04_0004c46c_ptr *entry2;
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  gen_callee_cc26a2_000507c4(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004993bc);
  }
  handle = gen_callee_18f7a7_00050678(frame.f_1c[0]);
  gen_callee_5725f3_002579ec(frame.f_1c);
  entry = gen_callee_425086_000a1d0c(handle);
  if (((u8) entry->f_300) != '\0')
  {
    entry2 = gen_callee_11d721_003275e0(0x18);
    word = entry->f_308;
    word2 = entry->f_30c;
    word4 = entry->f_314;
    handle = GT_LOAD_P(void, entry->f_304);
    word3 = entry->f_310;
    entry2->f_0 = entry->f_300_u32;
    entry2->f_c = word2;
    GT_STORE_P(entry2->f_4_ptr1 , handle);
    entry2->f_8 = word;
    entry2->f_10 = word3;
    entry2->f_14 = word4;
    gen_callee_f94103_fix6e7b4f_0024eab8(&frame.f_20, gen_data_004decf0, entry2, 0xffffffff, gen_func_0004b734, 0);
    if (((void *) object) != (&frame.f_20))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_20);
    }
    gen_callee_3403e7_002579ec(&frame.f_20);
    gen_data_004decec = gen_data_004decec + 1;
  }
  return;
}
