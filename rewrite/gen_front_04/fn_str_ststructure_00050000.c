/* GT PSP EBOOT 0x00050000 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_ststructure_00050000(s32 *object, GenObj_front_04_arg1_96c53d *object2)
{
  GenFrame_00050000 frame;
  GenObj_front_04_00050000_ptr *entry;
  s32 state;
  void *handle;
  s32 *handle2;
  s32 *handle3;
  s32 result;
  state = object2->f_0;
  if (state != 2)
  {
    handle3 = ((void *) object2) + 0xc;
    handle2 = handle3;
    do
    {
      result = object2->f_8;
      handle = GT_LOAD_P(void, object2->f_4);
      if (state == 0)
      {
        state = *object;
        if (state == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004997e0);
        }
        gen_callee_dbfa2e_00265b3c(frame.f_3c, handle);
        entry = gen_callee_583cf8_00257c20(0x38, 4);
        gen_callee_7fecae_00265b3c(frame.f_50, gen_str_004997f4);
        gen_callee_62f78b_0024e660(entry, frame.f_50);
        gen_callee_00f46b_00265d68(frame.f_50);
        GT_STORE_P(entry->f_0 , gen_tbl_004b39b8);
        GT_STORE_P(frame.f_4c , entry);
        gen_callee_ee699f_0024eab0(frame.f_40, &frame.f_4c);
        gen_callee_baca3d_0024f5a4(state, frame.f_3c, frame.f_40, 0xffffffff, result);
        gen_callee_3403e7_002579ec(frame.f_40);
        gen_callee_00f46b_00265d68(frame.f_3c);
        state = *handle3;
      }
      else
        if (state == 1)
      {
        state = *object;
        if (state == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004997e0);
        }
        gen_callee_dbfa2e_00265b3c(frame.f_34, handle);
        entry = gen_callee_583cf8_00257c20(0x38, 4);
        gen_callee_7fecae_00265b3c(frame.f_48, gen_str_004997ec);
        gen_callee_62f78b_0024e660(entry, frame.f_48);
        gen_callee_00f46b_00265d68(frame.f_48);
        GT_STORE_P(entry->f_0 , gen_tbl_004b3ca8);
        GT_STORE_P(frame.f_44 , entry);
        gen_callee_ee699f_0024eab0(frame.f_38, &frame.f_44);
        gen_callee_baca3d_0024f5a4(state, frame.f_34, frame.f_38, 0xffffffff, result);
        gen_callee_3403e7_002579ec(frame.f_38);
        gen_callee_00f46b_00265d68(frame.f_34);
        state = *handle3;
      }
      else
      {
        state = *handle3;
      }
      handle3 = ((void *) handle3) + 12;
      object2 = (void *) handle2;
      handle2 = ((void *) handle2) + 12;
    }
    while (state != 2);
  }
  return;
}
