/* GT PSP EBOOT 0x0034f58c - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_0034f58c(Arg0Object_f609fb *object)
{
  u8 word;
  u16 value;
  void *aux_ptr;
  u32 data_word;
  FUN_00355838();
  value = object->u16_16;
  word = (value & 0x14) != 0;
  if (word)
  {
    if ((value & 0x10) == 0)
    {
      data_word = gen_data_004dcdc8;
    }
    else
    {
      data_word = gen_data_004dcdcc;
    }
    *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (data_word & 0xffffff) | 0x5c000000;
    ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (data_word >> 0x18) | 0x5d000000;
    value = object->u16_16;
    GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  }
  if (((s16) value) < 0)
  {
    FUN_003510a8(object->u32_0);
  }
  else
  {
    aux_ptr = FUN_00350d28(gen_arru8_005655c8, object);
    FUN_1eba_003510a8(aux_ptr);
  }
  if (word)
  {
    *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (gen_data_00569044 & 0xffffff) | 0x5c000000;
    ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (gen_data_00569044 >> 0x18) | 0x5d000000;
    data_word = object->u32_1c;
    GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  }
  else
  {
    data_word = object->u32_1c;
  }
  if ((data_word & 0xf) == 0)
  {
    data_word = object->u32_18;
  }
  else
  {
    if ((data_word & 1) != 0)
    {
      FUN_00353154(0x65);
      data_word = object->u32_1c;
    }
    if ((data_word & 2) != 0)
    {
      FUN_00353154(0x66);
      data_word = object->u32_1c;
    }
    if ((data_word & 4) != 0)
    {
      FUN_00353154(0x67);
      data_word = object->u32_1c;
    }
    if ((data_word & 8) == 0)
    {
      data_word = object->u32_18;
    }
    else
    {
      FUN_00353154(0x68);
      data_word = object->u32_18;
    }
  }
  if ((data_word & 0x1e) != 0)
  {
    FUN_003531ac(data_word & 0x1e);
  }
  FUN_0035311c(0x1dc0);
  FUN_00353138(0xffff);
  return;
}
