/* GT PSP EBOOT 0x00296fd4 - leaf helper */
#include "p3_alclean_04.h"
#include "../include/gt_script.h"
void p3al_p3_alclean_04_00296fd4(Arg0Object_3d4ca6 *value, u32 value2, u32 *object3)
{
  u32 *aux_ptr;
  void *temp_ptr;
  void *cursor;
  cursor = GT_LOAD_P(void, value->voidptr_14);
  if (GT_SCRIPT_FAIL(value2 > ((value->voidptr_18 - value->voidptr_14) >> 2) + 0x1000u, "writes far past the end of a list"))
  {
    return;
  }
  if (((u32) ((((u8 *) GT_LOAD_P(void, value->voidptr_18)) - ((u8 *) cursor)) >> 2)) <= value2)
  {
    FUN_00296f28(value, value2);
    cursor = GT_LOAD_P(void, value->voidptr_14);
  }
  aux_ptr = cursor + (value2 * 4);
  if (aux_ptr == object3)
  {
    return;
  }
  FUN_00257ad8(aux_ptr, *object3);
  return;
}
