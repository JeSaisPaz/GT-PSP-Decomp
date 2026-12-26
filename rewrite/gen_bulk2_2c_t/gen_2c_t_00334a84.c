/* GT PSP EBOOT 0x00334a84 - leaf helper */
#include "gen_bulk2_2c_t.h"

u32 gen_2c_t_00334a84(void *value, u32 *object2)
{
  GenFrame_00334a84 frame;
  s32 offset;
  u32 result;
  u8 *handle;
  handle = frame.f_40;
  offset = gen_callee_00334a14(value);
  result = 0;
  if (offset != (-1))
  {
    if ((offset - 0x30U) < 10)
    {
      do
      {
        *handle = (s8) offset;
        offset = gen_callee_00334938(value);
        handle = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) handle)))))))))))) + 1;
        if (offset == (-1))
          break;
      }
      while ((offset - 0x30U) < 10);
      *handle = 0;
      result = gen_callee_00373bfc(frame.f_40);
      *object2 = result;
    }
    gen_callee_003348fc(value);
    result = 1;
  }
  return result;
}
