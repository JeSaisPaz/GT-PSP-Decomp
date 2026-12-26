/* GT PSP EBOOT 0x0005e7f4 - leaf helper */
#include "gen_sg2_c2.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 gen_sg2_c2_0005e7f4(GenObj_sg2_c2_arg0_1a6465 *object)
{
  GenFrame_0005e7f4 frame;
  u8 word;
  GenObj_sg2_c2_0005e7f4_tmp *handle;
  u32 result;
  u32 offset;
  u32 result2;
  void *handle2;
  u8 *handle3;
  s32 *handle4;
  GenObj_sg2_c2_0005e7f4_tmp *state;
  handle2 = (GenObj_sg2_c2_GenObjNest_0005e7f4_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005e7f4_1, object->f_0)) + 0x3f80);
  state = (GenObj_sg2_c2_0005e7f4_tmp *) gen_callee_50721c_0008d608(handle2);
  if ((state == 0) || ((state = (GenObj_sg2_c2_0005e7f4_tmp *) gen_callee_687a70_0008d544(handle2), state == 0)))
  {
    result = 0;
  }
  else
  {
    result = gen_callee_1dda05_0008d5c8(handle2);
    state = (GenObj_sg2_c2_0005e7f4_tmp *) gen_callee_488413_0008d5d4(handle2);
    gen_callee_a3bb82_000d25dc(frame.f_d0);
    gen_callee_40b6b6_0008c478(result, frame.f_d0);
    gen_callee_17df6f_00090444(frame.f_c8);
    gen_callee_51745b_0008c448(result, frame.f_c8);
    gen_callee_1e715f_0008ff7c(frame.f_c0);
    gen_callee_2bd10a_0008c418(result, frame.f_c0);
    gen_callee_b37b5d_0005db20(object, frame.f_d0, frame.f_c8, frame.f_c0, 0);
    offset = state->f_d8;
    frame.f_3c = (((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18);
    GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005e7f4_3, GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005e7f4_1, object->f_0)->f_3f50)->f_4 = frame.f_3c;
    if (0 < ((s32) frame.f_3c))
    {
      offset = 0;
      frame.f_40 = 0;
      label_1:
      gen_callee_c3494d_000a39ac(frame.f_b8, 0);

      gen_callee_5a70ff_0008c2ec(result, offset, frame.f_b8);
      state = (GenObj_sg2_c2_0005e7f4_tmp *) gen_callee_445fa3_0008be78(result, offset);
      handle3 = frame.f_a8;
      do
      {
        gen_callee_03ee26_00093b8c(handle3);
        handle3 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + 0x30);
        handle2 = 0;
      }
      while (handle3 != frame.f_48);
      handle4 = frame.f_b0;
      handle3 = frame.f_a8;
      do
      {
        if (((s32) (((u32)(__INTPTR_TYPE__) handle2))) < ((s32) (((u32)(__INTPTR_TYPE__) state))))
        {
          gen_callee_ee4214_0008c330(result, offset, handle2, handle3);
          *handle4 = (s32)(__INTPTR_TYPE__) handle3;
        }
        else
        {
          *handle4 = 0;
        }
        handle2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) + 1);
        handle3 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + 0x30);
        handle4 = (s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle4) + 4);
      }
      while (handle2 != ((void *) 2));
      state = (GenObj_sg2_c2_0005e7f4_tmp *)(__INTPTR_TYPE__) (GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005e7f4_3, GT_LOAD_P(GenObj_sg2_c2_GenObjNest_0005e7f4_1, object->f_0)->f_3f50)->f_0 + frame.f_40);
      result2 = gen_callee_a8c07d_000a1928(frame.f_b8);
      gen_callee_aa38b1_00059bf4((s32)(__INTPTR_TYPE__) state, result2, frame.f_b8, frame.f_b0);
      state = (GenObj_sg2_c2_0005e7f4_tmp *) gen_callee_e088d3_0005e150(object, offset);
      if (state != 0)
        goto label_2;
      for (handle3 = frame.f_78; gen_callee_93cdcb_000938b4(handle3), handle3 != frame.f_a8; handle3 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + (-0x30)))
      {
      }

      gen_callee_7ab1f8_000a3548(frame.f_b8);
      result = 0;
      goto label_3;
    }
    label_4:
    result = gen_callee_7bbd22_0005e2cc(object);

    label_3:
    gen_callee_b4b37b_0008fcc0(frame.f_c0);

    gen_callee_ad2b6c_00090028(frame.f_c8);
    gen_callee_cb7df2_000d1cf0(frame.f_d0);
  }
  return result;
  label_2:
  handle3 = frame.f_78;

  do
  {
    gen_callee_dce70a_000938b4(handle3);
    word = handle3 != frame.f_a8;
    handle3 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + (-0x30));
  }
  while (word);
  gen_callee_7ab1f8_000a3548(frame.f_b8);
  offset = offset + 1;
  frame.f_40 = frame.f_40 + 0x188;
  if (frame.f_3c == offset)
    goto label_4;
  goto label_1;
}
