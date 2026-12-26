/* GT PSP EBOOT 0x0012dd70 - leaf helper */
#include "p2r9g_b04_00.h"
u32 p2r9g_p2r9g_b04_00_0012dd70(Arg0Object_d04ccc *value, u32 value2, s32 value3, s32 value4)
{
  (void) value2;
  u32 result;
  s32 state;
  if (((value3 != (-1)) || ((result = 0, value4 != (-1)))) && ((value->s32_8 != value3) || ((result = 1, value->s32_c != value4))))
  {
    result = FUN_f5f9_001323fc();
    state = FUN_001328dc(result, ((u64) (u32) (value4) << 32) | (u32) (value3));
    result = 0;
    if (state != 0)
    {
      FUN_0012db58(value);
      result = FUN_f5f9_001323fc();
      FUN_00132584(result, ((u64) (u32) (value4) << 32) | (u32) (value3), GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_0012dd70_1, value->ptr_4));
      value->s32_8 = value3;
      value->s32_c = value4;
      if ((GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_0012dd70_1, value->ptr_4)->u32_0 != (-1)) || ((result = 1, GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_0012dd70_1, value->ptr_4)[1].u32_0 != (-1))))
      {
        state = FUN_0012dca0(value, 0, GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_0012dd70_1, value->ptr_4)->u32_0, GT_LOAD_P(LocalView_p2r9g_b04_00_NestedView_0012dd70_1, value->ptr_4)[1].u32_0);
        result = 0;
        if (state != 0)
        {
          result = 1;
        }
      }
    }
  }
  return result;
}
