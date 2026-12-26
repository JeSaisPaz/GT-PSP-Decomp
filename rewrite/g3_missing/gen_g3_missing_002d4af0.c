/* GT PSP EBOOT 0x002d4af0 - leaf helper */
#include "g3_missing.h"
u32 gen_g3_missing_002d4af0(u8 *object, s8 *object2)
{
  s8 state;
  s32 status;
  s8 mode;
  u8 *object2_bytes = (u8 *) object2;
  state = *object;
  if (state == '*')
  {
    status = gen_g3_missing_002d4af0(object + 1, object2);
    if (status == 0)
    {
      if ((*object2) == '\0')
      {
        return (u8) (0);
      }
      status = gen_g3_missing_002d4af0(object, (s8 *) (object2_bytes + 1));
      if (status == 0)
      {
        return (u8) (0);
      }
    }
    return (u8) (1);
  }
  if (state < '+')
  {
    if (state == '\0')
    {
      return (u8) ((*object2) == '\0');
    }
    mode = *object2;
  }
  else
  {
    if (state == '?')
    {
      if ((*object2) == '\0')
      {
        return (u8) (0);
      }
      goto label_1;
    }
    mode = *object2;
  }
  if (state != mode)
  {
    return (u8) (0);
  }
  label_1:
  status = gen_g3_missing_002d4af0(object + 1, (s8 *) (object2_bytes + 1));

  return (u8) (status != 0);
}
