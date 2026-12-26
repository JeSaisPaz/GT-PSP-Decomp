/* GT PSP EBOOT 0x00315948 - leaf helper */
#include "p2r5_b12_00.h"
u32 p2r5_p2r5_b12_00_00315948(Arg0Object_c58012 *object)
{
  s32 word;
  u32 value;
  void *aux_ptr;
  u32 *temp_ptr;
  aux_ptr = GT_LOAD_P(void, object->voidptr_0);
  temp_ptr = FUN_003c073c();
  if ((((((aux_ptr != temp_ptr) || ((value = 1, object->s32_4 == 0))) && ((aux_ptr = GT_LOAD_P(void, object->voidptr_0), temp_ptr = FUN_003c08b4(), (aux_ptr != temp_ptr) || ((value = 1, object->s32_4 == 0))))) && ((aux_ptr = GT_LOAD_P(void, object->voidptr_0), temp_ptr = FUN_003c05c4(), (aux_ptr != temp_ptr) || ((value = 1, object->s32_4 == 0))))) && ((aux_ptr = GT_LOAD_P(void, object->voidptr_0), temp_ptr = FUN_003c044c(), (aux_ptr != temp_ptr) || ((value = 1, object->s32_4 == 0))))) && (((((aux_ptr = GT_LOAD_P(void, object->voidptr_0), temp_ptr = FUN_003c02d4(), (aux_ptr != temp_ptr) || ((value = 1, object->s32_4 == 0)))) && ((aux_ptr = GT_LOAD_P(void, object->voidptr_0), temp_ptr = FUN_0039a8d4(), (aux_ptr != temp_ptr) || ((value = 1, object->s32_4 == 0))))) && ((aux_ptr = GT_LOAD_P(void, object->voidptr_0), temp_ptr = FUN_003c015c(), (aux_ptr != temp_ptr) || ((value = 1, object->s32_4 == 0))))) && (((aux_ptr = GT_LOAD_P(void, object->voidptr_0), temp_ptr = FUN_003bffe4(), (aux_ptr != temp_ptr) || ((value = 1, object->s32_4 == 0)))) && ((aux_ptr = GT_LOAD_P(void, object->voidptr_0), temp_ptr = FUN_003c0a2c(), (aux_ptr != temp_ptr) || ((value = 1, object->s32_4 == 0)))))))
  {
    aux_ptr = GT_LOAD_P(void, object->voidptr_0);
    temp_ptr = FUN_00398ebc();
    value = 0;
    if ((aux_ptr == temp_ptr) && ((value = 1, object->s32_4 == 0)))
    {
      value = 0;
    }
  }
  return value;
}
