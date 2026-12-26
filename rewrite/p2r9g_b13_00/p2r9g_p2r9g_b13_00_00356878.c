/* GT PSP EBOOT 0x00356878 - leaf helper */
#include "p2r9g_b13_00.h"
#include "../include/gt_fpu.h"
void p2r9g_p2r9g_b13_00_00356878(Arg0Object_0e669a *object, Arg0Object_0e669a *object2)
{
  u32 *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  u32 word;
  float value_f;
  float scale_f;
  if (gen_data_00568e6c != 0)
  {
    FUN_00355118(gen_arru8_00568e00, gen_data_00568e6c);
  }
  word = gen_data_005690c4;
  temp_ptr = GT_LOAD_P(void, gen_ptr_00568e60);
  call_ptr = ((u8 *) GT_LOAD_P(void, gen_ptr_00568e60)) - 0x20;
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_00568e60)) + (-0x20));
  GT_STORE_P(gen_ptr_00568e60 , call_ptr);
  *aux_ptr = gen_data_005690c4;
  *((u32 *) (((u8 *) temp_ptr) + (-0x1c))) = gt_fpu_bits(object->f32_0);
  value_f = object->f32_4;
  *((u32 *) (((u8 *) temp_ptr) + (-0x14))) = 0;
  *((u32 *) (((u8 *) temp_ptr) + (-0x18))) = gt_fpu_bits(value_f);
  *((u32 *) (((u8 *) temp_ptr) + (-0x10))) = word;
  *((u32 *) (((u8 *) temp_ptr) + (-0xc))) = gt_fpu_bits(object2->f32_0);
  scale_f = object2->f32_4;
  *((u32 *) (((u8 *) temp_ptr) + (-4))) = 0;
  *((u32 *) (((u8 *) temp_ptr) + (-8))) = gt_fpu_bits(scale_f);
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = ((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18) << 0x10) | 0x10000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (((u32) ((__UINTPTR_TYPE__) call_ptr)) & 0xffffff) | 0x1000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[2] = 0x1200019c;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[3] = 0x4060002;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 4);
  return;
}
