/* GT PSP EBOOT 0x002b3754 - select system language from region and configure impose. */
/* gt-local-literal: compiler switch table for language mapping */
#include "r5u_b8.h"

void r5u_b8_002b3754(void)
{
  s32 region;
  s32 preferred;
  s32 regions[14];
  s32 language;
  s32 selected;
  s32 count;
  s32 index;
  s32 current;
  s32 mode;
  u32 code;

  sceUtilityGetSystemParamInt(8, &region);
  preferred = r5u_callee_00331fd8(r5u_callee_002b9974(), r5u_data_004b02d0);
  switch (region)
  {
  case 0:
    language = 0;
    break;
  case 1:
    language = (preferred != 0) ? 1 : 2;
    break;
  case 2:
    language = 3;
    break;
  case 3:
    language = 4;
    break;
  case 4:
    language = 5;
    break;
  case 5:
    language = 6;
    break;
  case 6:
    language = 7;
    break;
  case 7:
    language = 8;
    break;
  case 8:
    language = 9;
    break;
  case 9:
    language = 10;
    break;
  case 10:
    language = 11;
    break;
  case 11:
    language = 12;
    break;
  default:
    language = 0;
    break;
  }
  selected = language;
  count = r5u_callee_002b95ec(regions, 14);
  if (count > 0)
  {
    index = 0;
    current = regions[0];
    for (;;)
    {
      selected = language;
      if (language == current)
      {
        break;
      }
      index++;
      selected = regions[0];
      if (count == index)
      {
        break;
      }
      current = regions[index];
    }
  }
  r5u_callee_00345858(r5u_data_00565524, (u32)selected);
  sceUtilityGetSystemParamInt(9, &mode);
  code = 0;
  switch (selected)
  {
  case 0:
    code = 0;
    break;
  case 1:
  case 2:
    code = 1;
    break;
  case 3:
    code = 2;
    break;
  case 4:
    code = 3;
    break;
  case 5:
    code = 4;
    break;
  case 6:
    code = 5;
    break;
  case 7:
    code = 6;
    break;
  case 8:
    code = 7;
    break;
  case 9:
    code = 8;
    break;
  case 10:
    code = 9;
    break;
  case 11:
    code = 10;
    break;
  case 12:
    code = 11;
    break;
  default:
    code = 0;
    break;
  }
  sceImposeSetLanguageMode(code, (u32)mode);
}
