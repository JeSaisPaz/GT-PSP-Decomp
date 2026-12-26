/* GT PSP EBOOT 0x00223fb0 - leaf helper */
#include "gen_sg2_b6.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

u32 gen_sg2_b6_00223fb0(s32 *object)
{
  GenFrame_00223fb0 frame;
  GenObj_sg2_b6_00223fb0_tmp *entry;
  s32 state;
  void *handle;
  void *handle2;
  s32 offset;
  u32 *handle3;
  void *handle4;
  handle3 = frame.f_68;
  state = gen_callee_fdfbd1_002b95ec(handle3, 0xe);
  gen_callee_bfce32_00294a70(&frame.f_6c);
  if (0 < state)
  {
    offset = 0;
    do
    {
      entry = GT_LOAD_P(void, frame.f_6c);
      handle4 = GT_LOAD_P(void, frame.f_6c) + 0x14;
      if (GT_LOAD_P(void, frame.f_6c) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a7890);
      }
      gen_callee_be5e01_00281b1c(frame.f_70, *handle3);
      handle = GT_LOAD_P(u8, entry->f_18);
      if (handle == GT_LOAD_P(void, entry->f_1c))
      {
        gen_callee_8fff3f_0038603c(handle4, handle, frame.f_70);
      }
      else
      {
        handle4 = 0;
        handle2 = (void *) handle; /* original at 0x224050 keeps v1=0 when handle is zero */
        if (handle != 0)
        {
          gen_callee_fdebd6_00272abc(handle, frame.f_70);
          handle2 = GT_LOAD_P(u8, entry->f_18);
        }
        GT_STORE_P(entry->f_18_ptr2 , (void *) (((u8 *) handle2) + 4));
      }
      offset = offset + 1;
      handle3 = (u32 *) (((u8 *) handle3) + 4);
      gen_callee_3403e7_002579ec(frame.f_70);
    }
    while (state != offset);
  }
  if (((void *) object) != (&frame.f_6c))
  {
    gen_callee_10fe37_fixd404c4_00257ad8(object, GT_LOAD_P(void, frame.f_6c));
  }
  return gen_callee_5725f3_fixde78b1_002579ec(&frame.f_6c);
}
