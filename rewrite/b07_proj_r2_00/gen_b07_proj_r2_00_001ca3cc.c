/* GT PSP EBOOT 0x001ca3cc - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001ca3cc(Arg0Object_be6ae0 *value, u32 value2)
{
  s32 offset;
  s32 state;
  s32 status;
  FUN_001fdc30(value, value2);
  offset = FUN_00164c38(value);
  if (offset == 0)
  {
    return;
  }
  FUN_003304e0(gen_arru8_004f1134);
  status = value->s32_198;
  offset = FUN_9ed2_001ca170(value, status);
  if ((-1) < offset)
  {
    offset = value->s32_1b0;
    state = value->s32_1b4;
    if (offset <= state)
    {
      do
      {
        if (offset != status)
        {
          status = FUN_001ca23c(value, offset);
          if (status == 0)
          {
            status = value->s32_198;
            state = value->s32_1b4;
          }
          else
          {
            FUN_001fdb7c(value, value2, status);
            state = value->s32_1b4;
            status = value->s32_198;
          }
        }
        offset = offset + 1;
      }
      while (offset <= state);
      offset = value->s32_1b0;
    }
    if (((offset <= status) && (status <= state)) && ((offset = FUN_001ca23c(value, status), offset != 0)))
    {
      FUN_001fdb7c(value, value2, offset);
    }
  }
  FUN_0033057c(gen_arru8_004f1134);
  return;
}
