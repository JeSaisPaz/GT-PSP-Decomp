/* GT PSP EBOOT 0x002a32cc - append a scalar, float or double value as bytes to a string sink. */
#include "r5u_b10.h"

void r5u_b10_002a32cc(s32 code, R5uB10FmtSlot_002a32cc *slot, void *output)
{
  R5uB10FmtObj_002a32cc *object;
  u64 value;
  u32 size;
  u32 little;
  u32 index;
  u32 shift_index;
  u8 buffer[16];
  union
  {
    float f;
    u32 u;
  } bits;

  value = 0;
  object = GT_LOAD_P(R5uB10FmtObj_002a32cc, slot->f_0);
  if (object != 0)
  {
    value = GT_LOAD_FN(GtFn_R5uB10FmtVt_002a32cc_f_50, GT_LOAD_P(R5uB10FmtVt_002a32cc, object->f_0)->f_50)(object, slot, output);
  }
  size = 0;
  little = 0;
  if (code == 'B' || code == 'b')
  {
    little = 1;
    size = 1;
  }
  else if (code == 'D' || code == 'd')
  {
    little = (code == 'd') ? 1u : 0u;
    value = 0;
    if (object != 0)
    {
      value = GT_LOAD_FN(GtFn_R5uB10FmtVt_002a32cc_f_58, GT_LOAD_P(R5uB10FmtVt_002a32cc, object->f_0)->f_58)(object, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) slot) + 0x0)))) + 0x0)))) + 0x58))));
    }
    size = 8;
  }
  else if (code == 'F' || code == 'f')
  {
    little = (code == 'f') ? 1u : 0u;
    bits.u = 0;
    if (object != 0)
    {
      bits.f = GT_LOAD_FN(GtFn_R5uB10FmtVt_002a32cc_f_54, GT_LOAD_P(R5uB10FmtVt_002a32cc, object->f_0)->f_54)(object);
    }
    value = bits.u;
    size = 4;
  }
  else if (code == 'I' || code == 'i')
  {
    little = (code == 'i') ? 1u : 0u;
    size = 4;
  }
  else if (code == 'L' || code == 'l')
  {
    little = (code == 'l') ? 1u : 0u;
    size = 8;
  }
  else if (code == 'S' || code == 's')
  {
    little = (code == 's') ? 1u : 0u;
    size = 2;
  }
  index = 0;
  while (index < size)
  {
    shift_index = little ? index : (size - 1 - index);
    buffer[index] = (u8)(value >> (shift_index * 8));
    index = index + 1;
  }
  r5u_callee_003ead1c(output, buffer, size);
}
