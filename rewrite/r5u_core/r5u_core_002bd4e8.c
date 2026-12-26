/* GT PSP EBOOT 0x002bd4e8 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002bd4e8(R5uObj_002bd4e8_value *value, R5uObj_002bd4e8_object2 *object2)
{
  void *handle;
  s32 state;
  void *handle2;
  s32 offset;
  u32 offset2;
  if ((value->f_3e & 1) == 0)
  {
    if (value->f_3c != 0)
    {
      offset2 = 0;
      offset = 0;
      do
      {
        offset2 = offset2 + 1;
        handle2 = GT_LOAD_FN(R5uVfn_002bd4e8_1, GT_LOAD_P(R5uVt_002bd4e8_object2, object2->f_0)->f_8)(object2);
        handle = r5u_callee_002be42c(value->f_38 + offset);
        state = r5u_callee_003778c4(handle2, handle);
        if (state == 0)
        {
          handle2 = GT_LOAD_FN(R5uVfn_002bd4e8_1, GT_LOAD_P(R5uVt_002bd4e8_object2, object2->f_0)->f_c)(object2);
          handle = r5u_callee_002be434(value->f_38 + offset);
          state = r5u_callee_003778c4(handle2, handle);
          if (state == 0)
          {
            offset = value->f_38 + offset;
            goto check;
          }
        }
        offset = offset + 0x2c;
      }
      while (offset2 < value->f_3c_u16);
    }
    return 0;
  }
  offset = value->f_38;
check:
  if (offset == 0)
  {
    return 0;
  }
  r5u_callee_002be2ec(offset, object2);
  return 1;
}
