/* GT PSP EBOOT 0x001605c4 - leaf helper */
#include "b05_ui_r2_00.h"
u32 fn_str_eventtrace_001605c4(s32 *object)
{
  Frame_001605c4 frame;
  s32 *aux_ptr;
  u32 result;
  s32 state;
  u32 *temp_ptr;
  u32 call_result;
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  FUN_00382fb0(state, gen_str_0049e358, gt_u32_from_ptr((const void *)gen_func_0016028c));
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  FUN_00382fb0(state, gen_str_0049e368, gt_u32_from_ptr((const void *)gen_func_00160294));
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  FUN_003e2098(state, gen_str_0049e378, gt_u32_from_ptr((const void *)gen_func_0016029c), gt_u32_from_ptr((const void *)gen_func_0016029c));
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  FUN_003e2098(state, gen_str_0049e380, gt_u32_from_ptr((const void *)gen_func_0016032c), gt_u32_from_ptr((const void *)gen_func_0016032c));
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  FUN_003e2098(state, gen_str_0049e38c, gt_u32_from_ptr((const void *)gen_func_001603bc), gt_u32_from_ptr((const void *)gen_func_001603bc));
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  FUN_003e2154(state, gen_str_0049e39c, 0, gt_u32_from_ptr((const void *)gen_func_00160b48));
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  FUN_003e2154(state, gen_str_0049e3ac, 0, gt_u32_from_ptr((const void *)gen_func_00160b48));
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  FUN_003e2098(state, gen_str_0049e3bc, gt_u32_from_ptr((const void *)gen_func_0016044c), gt_u32_from_ptr((const void *)gen_func_0016044c));
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  FUN_003e2098(state, gen_str_0049e3cc, gt_u32_from_ptr((const void *)gen_func_001604e4), gt_u32_from_ptr((const void *)gen_func_001604e4));
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  FUN_003e2098(state, gen_str_0049e3e0, gt_u32_from_ptr((const void *)gen_func_0016057c), gt_u32_from_ptr((const void *)gen_func_0016057c));
  if ((gen_u8_004ef900 == '\0') && ((state = FUN_0036041c(gen_arrs8_004ef900), state != 0)))
  {
    gen_data_004ef908 = FUN_0020d70c();
    gen_data_004ef90c = FUN_0020b03c();
    gen_data_004ef910 = FUN_0020a844();
    gen_data_004ef914 = FUN_00208f80();
    gen_data_004ef918 = FUN_00208918();
    gen_data_004ef91c = FUN_002084bc();
    gen_data_004ef920 = FUN_00208060();
    gen_data_004ef924 = FUN_002079b8();
    gen_data_004ef928 = FUN_00202e14();
    gen_data_004ef92c = FUN_00200bd0();
    gen_data_004ef930 = FUN_001ffa78();
    gen_data_004ef934 = FUN_001ff55c();
    gen_data_004ef938 = FUN_001fc3b4();
    gen_data_004ef93c = FUN_001fb128();
    gen_data_004ef940 = FUN_001fadfc();
    gen_data_004ef944 = FUN_001f9f80();
    gen_data_004ef948 = FUN_001f9934();
    gen_data_004ef94c = FUN_001f88bc();
    gen_data_004ef950 = FUN_001f78d4();
    gen_data_004ef954 = FUN_001f3860();
    gen_data_004ef958 = FUN_001f20e4();
    gen_data_004ef95c = FUN_001f1a90();
    gen_data_004ef960 = FUN_001f143c();
    gen_data_004ef964 = FUN_001ed6e8();
    gen_data_004ef968 = FUN_001ecbf0();
    gen_data_004ef96c = FUN_001e99e4();
    gen_data_004ef970 = FUN_001e94c0();
    gen_data_004ef974 = FUN_001e8f9c();
    gen_data_004ef978 = FUN_001e0d18();
    gen_data_004ef97c = FUN_001db9e4();
    gen_data_004ef980 = FUN_001d68b0();
    gen_data_004ef984 = FUN_001d4374();
    gen_data_004ef988 = FUN_001d1b30();
    gen_data_004ef98c = FUN_001d1458();
    gen_data_004ef990 = FUN_001d0ff8();
    gen_data_004ef994 = FUN_001d0ca0();
    gen_data_004ef998 = FUN_001c8898();
    gen_data_004ef99c = FUN_001c66c0();
    gen_data_004ef9a0 = FUN_001c00a0();
    gen_data_004ef9a4 = FUN_001bf5f0();
    gen_data_004ef9a8 = FUN_001bd6e8();
    gen_data_004ef9ac = FUN_001ba7f0();
    gen_data_004ef9b0 = FUN_001b63dc();
    gen_data_004ef9b4 = FUN_001b5e60();
    gen_data_004ef9b8 = FUN_001b52a4();
    gen_data_004ef9bc = FUN_001b17e4();
    gen_data_004ef9c0 = FUN_001b0fc4();
    gen_data_004ef9c4 = FUN_001b07f4();
    gen_data_004ef9c8 = FUN_001af404();
    gen_data_004ef9cc = FUN_001a48b8();
    gen_data_004ef9d0 = FUN_001a2920();
    gen_data_004ef9d4 = FUN_0019eb50();
    gen_data_004ef9d8 = FUN_0019e4e4();
    gen_data_004ef9dc = FUN_0019c6cc();
    gen_data_004ef9e0 = FUN_00199000();
    gen_data_004ef9e4 = FUN_00198210();
    gen_data_004ef9e8 = FUN_001978ac();
    gen_data_004ef9ec = FUN_00195674();
    gen_data_004ef9f0 = FUN_00191c6c();
    gen_data_004ef9f4 = FUN_00190488();
    gen_data_004ef9f8 = FUN_0018e2dc();
    gen_data_004ef9fc = FUN_0018dacc();
    gen_data_004efa00 = FUN_0020de30();
    gen_data_004efa04 = FUN_0018d5f0();
    gen_data_004efa08 = FUN_00189810();
    gen_data_004efa0c = FUN_00184ed8();
    gen_data_004efa10 = FUN_0017a284();
    gen_data_004efa14 = FUN_001796c0();
    gen_data_004efa18 = FUN_0017321c();
    gen_data_004efa1c = FUN_00172cd0();
    gen_data_004efa20 = FUN_001727ac();
    gen_data_004efa24 = FUN_001702a4();
    gen_data_004efa28 = FUN_00161b18();
    gen_data_004efa2c = FUN_00161418();
    gen_data_004efa30 = thunk_FUN_002101ac();
    FUN_00360494(gen_arru8_004ef900);
  }
  state = *object;
  if (gen_data_004ef908 != 0)
  {
    temp_ptr = gen_arru32_004ef908;
    do
    {
      if (state == 0)
      {
        FUN_00257b7c(gen_str_0049e350);
      }
      FUN_00278c30(state, *temp_ptr);
      aux_ptr = (void *) (((u8 *) temp_ptr) + 4);
      state = *object;
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
    }
    while ((*aux_ptr) != 0);
  }
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  result = FUN_001c0100();
  FUN_00278c30(state, result);
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  call_result = FUN_001c00f4();
  FUN_00278c30(state, call_result);
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_0049e350);
  }
  fn_str_msystemosk_0018d490(frame.slot_30);
  FUN_00278e50(state, frame.slot_30);
  return FUN_002579ec(frame.slot_30);
}
