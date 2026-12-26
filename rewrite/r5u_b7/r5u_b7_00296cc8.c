/* GT PSP EBOOT 0x00296cc8 - resize a vector and copy object elements into it */
#include "r5u_b7.h"

void r5u_b7_00296cc8(R5uB7Target_00296cc8 *target, R5uB7Holder_00296cc8 *holder)
{
  R5uB7Obj_00296cc8 *object;
  u32 count;
  u32 old_count;
  u32 index;
  void *fill GT_SLOT_INIT;
  void *item GT_SLOT_INIT;

  object = GT_LOAD_P(R5uB7Obj_00296cc8, holder->f_0);
  if (object == 0)
  {
    r5u_callee_00257b7c(r5u_str_004ae328);
  }
  count = GT_LOAD_FN(GtFn_R5uB7Vt_00296cc8_f_7c, GT_LOAD_P(R5uB7Vt_00296cc8, object->f_0)->f_7c)(object);
  fill = 0;
  r5u_callee_00272aa0(&fill);
  old_count = (u32)(GT_LOAD_P(GT_PTR32(void), target->f_18) - GT_LOAD_P(GT_PTR32(void), target->f_14));
  if (count < old_count)
  {
    r5u_callee_00381798(&target->f_14, GT_LOAD_P(GT_PTR32(void), target->f_14) + count, GT_LOAD_P(GT_PTR32(void), target->f_18));
  }
  else
  {
    r5u_callee_00381f30(&target->f_14, GT_LOAD_P(GT_PTR32(void), target->f_18), count - old_count, &fill);
  }
  r5u_callee_002579ec(&fill);
  if (count != 0)
  {
    for (index = 0; index < count; index++)
    {
      object = GT_LOAD_P(R5uB7Obj_00296cc8, holder->f_0);
      if (object == 0)
      {
        r5u_callee_00257b7c(r5u_str_004ae328);
      }
      item = 0;
      GT_LOAD_FN(GtFn_R5uB7Vt_00296cc8_f_84, GT_LOAD_P(R5uB7Vt_00296cc8, object->f_0)->f_84)(&item, object, index);
      if (&GT_LOAD_P(GT_PTR32(void), target->f_14)[index] != (GT_PTR32(void) *) &item)
      {
        r5u_callee_00257ad8(&GT_LOAD_P(GT_PTR32(void), target->f_14)[index], item);
      }
      r5u_callee_002579ec(&item);
    }
  }
}
