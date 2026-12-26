/* GT PSP EBOOT 0x000f1f08 - leaf helper */
#include "p2_b03_00.h"
void *gen_p2_b03_00_000f1f08(Arg0Object_9d907d *value, void *object2)
{
  Frame_000f1f08 frame;
  LocalView_p2_b03_00_000f1f08_tmp *object_ptr;
  FUN_000f2fc8(frame.slot_160, object2);
  FUN_0035311c(0x481);
  FUN_00350fb8(0x6d);
  FUN_00350fb8(100);
  FUN_00350fb8(0x78);
  FUN_0035477c(GenBitsF32((u32) 0x3d4ccccd), 6);
  FUN_00350fb8(0x6c);
  FUN_00354a74(0);
  FUN_00354ad0(1, 1, 1, 1);
  FUN_00350fb8(0x6a);
  FUN_00354874(0x8002);
  FUN_003544d0(0x400, 0x302, 1);
  FUN_00351aac(0, 1);
  FUN_00351aac(2, 0x8000);
  FUN_00351aac(1, 0);
  FUN_00351aac(5, 1);
  FUN_00351aac(6, 1);
  FUN_00351aac(4, 1);
  FUN_00351aac(3, 1);
  FUN_00351b90();
  FUN_5ca4_00352a00(0);
  FUN_003529a0();
  FUN_00352510();
  FUN_00350fb8(2);
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f1f08_tmp, value->ptr_4);
  if (object_ptr == 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f1f08_tmp, value->ptr_18);
  }
  else
  {
    do
    {
      FUN_000f3490(object_ptr, frame.slot_160);
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f1f08_tmp, object_ptr->ptr_108);
    }
    while (object_ptr != 0);
    object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f1f08_tmp, value->ptr_18);
  }
  if ((object_ptr != 0) && ((-1) < value->s32_1c))
  {
    FUN_00354874(2);
    thunk_FUN_0034e578(GT_LOAD_P(LocalView_p2_b03_00_000f1f08_tmp, value->ptr_18)->s32_18 + (value->s32_1c * 0x98), 0);
    for (object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f1f08_tmp, value->ptr_4); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f1f08_tmp, object_ptr->ptr_108))
    {
      FUN_000f34dc(object_ptr, frame.slot_160);
    }

  }
  FUN_00352940();
  FUN_00350fb8(0x8002);
  FUN_00354a74(1);
  return FUN_00354874(0x6d);
}
