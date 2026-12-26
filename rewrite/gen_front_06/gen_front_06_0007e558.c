/* GT PSP EBOOT 0x0007e558 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007e558(GenObj_front_06_arg0_dc67d3 *value)
{
  s8 *handle;
  GenObj_front_06_0007e558_ptr2 *entry;
  u32 word;
  GenObj_front_06_0007e558_tmp2 *entry2;
  GenObj_front_06_0007e558_tmp3 *entry3;
  s32 offset;
  u32 *handle2;
  float fvalue;
  word = value->f_16e0;
  handle2 = &value->f_16e0;
  if ((word & 1) != 0)
  {
    value->f_140 = value->f_c18;
    value->f_144 = value->f_c1c;
    value->f_148 = value->f_c20;
    value->f_164 = value->f_c3c;
    value->f_168 = value->f_c40;
    value->f_16c = value->f_c44;
    value->f_170 = value->f_c48;
    word = value->f_16e0;
  }
  if ((word & 0x40) == 0)
  {
    fvalue = value->f_1b8;
  }
  else
  {
    value->f_1b8 = value->f_c90;
    fvalue = value->f_1b8;
  }
  value->f_1b8 = GenMulF(fvalue, value->f_16e8);
  if ((word & 2) != 0)
  {
    value->f_130 = value->f_c08;
    value->f_134 = value->f_c0c;
    value->f_138 = value->f_c10;
    value->f_13c = value->f_c14;
    word = value->f_16e0;
  }
  if ((word & 4) == 0)
  {
    word = *handle2;
  }
  else
  {
    entry3 = 0;
    entry2 = (void *) (&value->f_1060);
    do
    {
      entry3 = ((void *) entry3) + 1;
      *((u32 *) (((void *) entry2) + (-2756))) = entry2->f_14;
      *((u32 *) (((void *) entry2) + (-2752))) = entry2->f_18;
      *((u32 *) (((void *) entry2) + (-2748))) = entry2->f_1c;
      entry2 = ((void *) entry2) + 0x24;
    }
    while (entry3 != ((void *) 4));
    word = *handle2;
  }
  if ((word & 8) == 0)
  {
    fvalue = value->f_16e4;
  }
  else
  {
    entry3 = 0;
    entry2 = (void *) value;
    do
    {
      entry3 = ((void *) entry3) + 1;
      entry2->f_588 = entry2->f_1060;
      entry2->f_590 = GenBitsF32((u32) entry2->f_1068);
      entry2->f_58c = entry2->f_1064;
      entry2 = ((void *) entry2) + 0x24;
    }
    while (entry3 != ((void *) 4));
    fvalue = value->f_16e4;
  }
  entry2 = (void *) value;
  if (fvalue == 0.0f)
  {
    word = *handle2;
  }
  else
  {
    while (1)
    {
      entry2->f_590 = GenMulF(fvalue, 0.017453292f);
      if ((((void *) entry2) + 0x24) == (((void *) value) + 0x48))
        break;
      fvalue = value->f_16e4;
      entry2 = ((void *) entry2) + 0x24;
    }

    word = *handle2;
  }
  if ((word & 0x10) != 0)
  {
    entry3 = 0;
    entry = ((void *) value) + 0x2d0;
    entry2 = (void *) value;
    do
    {
      entry3 = ((void *) entry3) + 1;
      entry2->f_594 = entry2->f_106c;
      entry2 = ((void *) entry2) + 0x24;
      entry->f_0 = entry->f_ad8;
      entry = ((void *) entry) + 184;
    }
    while (entry3 != ((void *) 4));
    word = *handle2;
  }
  if ((word & 0x20) != 0)
  {
    offset = 4;
    entry2 = (void *) value;
    entry3 = (void *) value;
    do
    {
      handle = ((void *) entry2) + 0xdc4;
      offset = offset + (-1);
      entry2->f_2ec = *handle;
      entry2 = ((void *) entry2) + 0xb8;
      if ((*handle) == '\0')
      {
        entry3->f_594 = 0x47c35000;
      }
      entry3 = ((void *) entry3) + 0x24;
    }
    while (offset != 0);
    word = *handle2;
  }
  if ((word & 0x80) != 0)
  {
    value->f_194 = value->f_c6c;
    value->f_198 = value->f_c70;
    word = *handle2;
  }
  if ((word & 0x100) != 0)
  {
    value->f_1a4 = value->f_c7c;
    word = *handle2;
  }
  if ((word & 0x200) != 0)
  {
    value->f_1a8 = value->f_c80;
    word = *handle2;
  }
  if ((word & 0x400) != 0)
  {
    value->f_1b0 = value->f_c88;
    word = *handle2;
  }
  if ((word & 0x800) != 0)
  {
    value->f_1b4 = value->f_c8c;
    word = *handle2;
  }
  if ((word & 0x1000) != 0)
  {
    value->f_be8 = (value->f_be8 & 0xffffc3ff) | (value->f_16c0 & 0x3c00);
    word = *handle2;
  }
  if ((word & 0x2000) != 0)
  {
    value->f_188 = value->f_c60;
    value->f_190 = value->f_c68;
    word = *handle2;
  }
  if ((word & 0x4000) != 0)
  {
    value->f_1f8 = value->f_cd0;
    value->f_204 = value->f_cdc;
    value->f_1fc = value->f_cd4;
    value->f_200 = value->f_cd8;
  }
  return;
}
