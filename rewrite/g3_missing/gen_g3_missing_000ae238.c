/* GT PSP EBOOT 0x000ae238 - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_000ae238(Arg0Object_ee978a *value)
{
  Frame_000ae238 frame;
  u32 word;
  u32 result;
  u64 call_result;
  if (value->u8_328 != '\0')
  {
    result = value->u32_2fc >> 0x10;
    word = value->u32_2fc << 0x10;
    call_result = ((((u64) result) << 32) | ((u32) word)) | 0x330e;
    value->u8_329 = 2;
    if ((value->s32_300 != 0) || (value->s32_304 != 0))
    {
      call_result = FUN_0036c8c4(word | 0x330e, result, value->s32_300, value->s32_304);
    }
    value->u64_308 = call_result;
    FUN_000b0080(((void *) value) + 0x310, 1);
    GT_STORE_P(frame.slot_30 , (void *) ((GenCode ) ((__INTPTR_TYPE__) gt_u32_from_ptr((const void *) gen_func_000b0938))));
    frame.slot_2c = 0;
    FUN_003acc98(GT_LOAD_P(s32, value->ptr_2e4), GT_LOAD_P(s32, value->ptr_2ec), &frame.slot_30);
  }
  return;
}
