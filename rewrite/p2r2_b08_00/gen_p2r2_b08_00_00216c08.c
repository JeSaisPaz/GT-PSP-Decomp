/* GT PSP EBOOT 0x00216c08 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00216c08(s32 *object)
{
  Frame_00216c08 frame;
  s32 state;
  LocalView_p2r2_b08_00_00216c08_ptr *object_ptr;
  if ((gen_u8_004f23e0 == '\0') && ((state = FUN_8ad3_0036041c(gen_arrs8_004f23e0), state != 0)))
  {
    gen_data_004f23e8 = FUN_00226110();
    gen_data_004f23ec = FUN_0021f79c();
    gen_data_004f23f0 = FUN_0021de28();
    gen_data_004f23f4 = FUN_0021d4c8();
    gen_data_004f23f8 = FUN_0021c814();
    gen_data_004f23fc = FUN_00218ad0();
    gen_data_004f2400 = FUN_002180b0();
    gen_data_004f2404 = FUN_002172dc();
    FUN_00360494(gen_arru8_004f23e0);
  }
  if (gen_data_004f23e8 != 0)
  {
    state = *object;
    object_ptr = (void *) gen_arru32_004f23e8;
    while (1)
    {
      if (state == 0)
      {
        FUN_00257b7c(gen_str_004a5e50);
      }
      FUN_00278c30(state, object_ptr->u32_0);
      if (object_ptr->u32_4 == 0)
        break;
      state = *object;
      object_ptr = (void *) (&object_ptr->u32_4);
    }

  }
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a5e50);
  }
  fn_str_timetostring_0022582c(frame.slot_24);
  FUN_00278e50(state, frame.slot_24);
  FUN_002579ec(frame.slot_24);
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a5e50);
  }
  fn_str_execgame_00225588(frame.slot_28);
  FUN_00278e50(state, frame.slot_28);
  FUN_002579ec(frame.slot_28);
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a5e50);
  }
  fn_str_joinadhoc_e457_00216edc(frame.slot_2c);
  FUN_00278e50(state, frame.slot_2c);
  FUN_002579ec(frame.slot_2c);
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a5e50);
  }
  fn_str_getgrimurl_002238b0(frame.slot_30);
  FUN_00278e50(state, frame.slot_30);
  FUN_002579ec(frame.slot_30);
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a5e50);
  }
  fn_str_existpatch_002230ac(frame.slot_34);
  FUN_00278e50(state, frame.slot_34);
  FUN_002579ec(frame.slot_34);
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a5e50);
  }
  fn_str_getunitofrpm_00221498(frame.slot_38);
  FUN_00278e50(state, frame.slot_38);
  FUN_002579ec(frame.slot_38);
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a5e50);
  }
  fn_str_getmoneystring_00222b98(frame.slot_3c);
  FUN_00278e50(state, frame.slot_3c);
  FUN_002579ec(frame.slot_3c);
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a5e50);
  }
  fn_str_finalize_0021c010(frame.slot_40);
  FUN_00278e50(state, frame.slot_40);
  FUN_002579ec(frame.slot_40);
  fn_str_monaural_normal_00226724(object);
  fn_str_stereo_normal_00226824(object);
  fn_str_surround_normal_002265f8(object);
  fn_str_resultcodeok_00226950(object);
  return fn_str_uselogofont_0021ad68(object);
}
