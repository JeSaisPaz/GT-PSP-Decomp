/* GT PSP EBOOT 0x0027a450 - leaf helper */
#include "p3_v10_r5_up49.h"
Arg0Object_7ae45c *p3v10_p3_v10_r5_up49_0027a450(Arg0Object_7ae45c *value, Arg1Object_4ac71e *value2)
{
  if (((void *) value) != value2)
  {
    FUN_6c6e_0026623c(((void *) value) + 0x18, ((void *) value2) + 0x18);
    if ((&value->s32_1c) != (&value2->s32_1c))
    {
      if (value2->s32_1c != 0)
      {
        FUN_00257a08(value2->s32_1c);
      }
      if (value->s32_1c != 0)
      {
        FUN_00257930(GT_LOAD_P(void, value->voidptr_1c));
      }
      value->u32_1c = value2->u32_1c;
    }
    if ((((void *) value) + 0x20) != (((void *) value2) + 0x20))
    {
      FUN_004240a0((Arg0Object_7ae45c *) (((u8 *) value) + 0x20), (Arg1Object_4ac71e *) (((u8 *) value2) + 0x20));
    }
  }
  return value;
}
