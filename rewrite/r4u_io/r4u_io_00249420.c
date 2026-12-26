/* GT PSP EBOOT 0x00249420 - leaf helper */
#include "r4u_io.h"

void r4u_io_00249420(R4uObj_00249420_object *object)
{
  object->f_3c = 0xffffffff;
  object->f_44 = 0xff000000;
  object->f_80 = 0x3f800000;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0x44200000;
  object->f_c = 0x43f00000;
  object->f_10 = 0;
  object->f_14 = 0;
  object->f_18 = 0x44200000;
  object->f_1c = 0x43f00000;
  object->f_20 = 0x3f800000;
  object->f_24 = 0x3f800000;
  object->f_28 = 0;
  object->f_2c = 0;
  object->f_30 = 0;
  object->f_34 = 0;
  object->f_38 = 0;
  object->f_40 = 0xff000000;
  object->f_5c = 0;
  object->f_60 = 0;
  object->f_64 = 0;
  object->f_68 = 0;
  object->f_6c = 0;
  object->f_70 = 0;
  object->f_74 = 0;
  object->f_78 = 0;
  object->f_7c = 0x3f800000;
  object->f_84 = 0;
  object->f_88 = 0;
  object->f_8c = 0;
  object->f_90 = 0;
  object->f_94 = 0;
  object->f_98 = 0;
  object->f_58_u8 = 0;
  object->f_50 = 0x44200000;
  object->f_58 = (object->f_58 & 0xffff5cff) | 0x1c00;
  object->f_4c = 0;
  object->f_54 = 0x43f00000;
  object->f_9c = 0;
  object->f_a0 = 0;
  object->f_a4 = 0;
  object->f_48 = 0;
  return;
}
