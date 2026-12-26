/* GT PSP EBOOT 0x0004c080 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcarparameter_0004c080(u8 *object, void *object2)
{
  (void) object2;
  GenFrame_0004c080 frame;
  void *handle;
  u8 *cursor;
  u32 *handle2;
  u32 word;
  u32 word2;
  GenObj_front_04_0004c080_ptr3 *entry;
  GenObj_front_04_0004c080_ptr3 *entry2;
  gen_callee_cc26a2_000507c4(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004993bc);
  }
  handle = gen_callee_18f7a7_00050678(frame.f_1c[0]);
  gen_callee_5725f3_002579ec(frame.f_1c);
  cursor = gen_callee_425086_000a1d0c(handle);
  handle2 = gen_callee_11d721_003275e0(0x60);
  entry2 = (void *) (cursor + 0x1e8);
  entry = (void *) handle2;
  do
  {
    handle = GT_LOAD_P(void, entry2->f_4);
    word = entry2->f_8;
    word2 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    entry2 = ((void *) entry2) + 0x10;
    GT_STORE_P(entry->f_4_ptr1 , handle);
    entry->f_8 = word;
    entry->f_c = word2;
    entry = ((void *) entry) + 0x10;
  }
  while (((void *) entry2) != ((void *) (cursor + 0x248)));
  gen_callee_f94103_fix6e7b4f_0024eab8(&frame.f_20, gen_data_004ded00, handle2, 0xffffffff, gen_func_0004b734, 0);
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_20);
  }
  gen_callee_3403e7_002579ec(&frame.f_20);
  gen_data_004decec = gen_data_004decec + 1;
  return;
}
