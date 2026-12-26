/* GT PSP EBOOT 0x003917d8 - leaf helper */
#include "p2r9g_b14_00.h"
s32 *p2r9g_p2r9g_b14_00_003917d8(s32 *object, s32 *object2)
{
  Frame_003917d8 frame;
  s32 state;
  u8 *aux_ptr;
  u32 *temp_ptr;
  u8 *cursor;
  void *scan_ptr;
  void *walk_ptr;
  scan_ptr = (void *) ((__INTPTR_TYPE__) (*object));
  walk_ptr = (void *) ((__INTPTR_TYPE__) (*object2));
  temp_ptr = walk_ptr + (-0xc);
  if ((scan_ptr + (-0xc)) != temp_ptr)
  {
    if ((*((s32 *) (walk_ptr + (-4)))) < 0)
    {
      cursor = (void *) FUN_00390288(temp_ptr, frame.slot_30, 0);
      scan_ptr = (void *) ((__INTPTR_TYPE__) (*object));
    }
    else
    {
      cursor = walk_ptr;
      if (temp_ptr != gen_arru32_00571298)
      {
        thunk_FUN_0035c804(cursor + (-4), 1);
        scan_ptr = (void *) ((__INTPTR_TYPE__) (*object));
      }
    }
    if ((scan_ptr + (-0xc)) == gen_arru8_00571298)
    {
      *object = (s32) ((__INTPTR_TYPE__) cursor);
    }
    else
    {
      state = FUN_0035c804(scan_ptr + (-4), 0xffffffff);
      if (state < 1)
      {
        thunk_FUN_182d_00331254(scan_ptr + (-0xc), frame.slot_30);
        *object = (s32) ((__INTPTR_TYPE__) cursor);
      }
      else
      {
        *object = (s32) ((__INTPTR_TYPE__) cursor);
      }
    }
  }
  return object;
}
