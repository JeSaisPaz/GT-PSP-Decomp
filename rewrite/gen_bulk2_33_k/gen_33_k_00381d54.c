/* GT PSP EBOOT 0x00381d54 - leaf helper */
#include "gen_bulk2_33_k.h"

u32 gen_33_k_00381d54(GenObj_33_k_arg0_44eaa9 *object)
{
  GenObj_33_k_00381d54_ptr *entry;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004b2fe0);
  if (((void *) object) != ((u32 *) 0xffffffc4))
  {
    entry = ((void *) object) + 0xa0;
    offset = 0x1a;
    if ((((void *) object) + 0x3c) == (((void *) object) + 0xa4))
    {
      offset = object->f_38;
      goto label_1;
    }
    do
    {
      if (GT_LOAD_P(s32, entry->f_0) != 0)
      {
        gen_callee_00257930(GT_LOAD_P(s32, entry->f_0));
      }
      offset = offset + (-1);
      entry = ((void *) entry) + (-4);
    }
    while (offset != 0);
  }
  offset = object->f_38;
  label_1:
  if (offset != 0)
  {
    gen_callee2_00257930((void *) ((__INTPTR_TYPE__) offset));
  }

  gen_callee_002794e4(object);
  return gen_callee_00257c54(object, 0xa4, 4);
}
