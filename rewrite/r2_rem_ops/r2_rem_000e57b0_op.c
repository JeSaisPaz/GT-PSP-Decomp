/* GT PSP EBOOT 0x000e57b0 - callback (not in Ghidra's function list): forward (value, index) to the
   object's child at +0x134 through its vtable, slot 0x88 for index -1, else slot 0x84 */
#include "r2_rem_ops.h"

typedef void (*RemChildFn_000e57b0)(void *child, u32 value, s32 index);

void r2_rem_000e57b0_op(u32 value, s32 index, void *object, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) fvalue8;
  (void) fvalue9;
  (void) fvalue10;
  (void) value4;
  (void) value5;
  (void) value6;
  (void) fvalue7;
  u8 *child;
  const u8 *vtable;
  u32 slot;

  if (object == 0)
    return;
  child = GT_LOAD_P(u8, *(GT_PTR32(u8) *) (void *) ((u8 *) object + 0x134));
  if (child == 0)
    return;
  vtable = GT_LOAD_P(const u8, *(GT_PTR32(const u8) *) (void *) child);
  slot = (index == -1) ? 0x88 : 0x84;
  GT_LOAD_FN(RemChildFn_000e57b0, *(const GT_FNPTR32(RemChildFn_000e57b0) *) (const void *) (vtable + slot))(child, value, index);
}
