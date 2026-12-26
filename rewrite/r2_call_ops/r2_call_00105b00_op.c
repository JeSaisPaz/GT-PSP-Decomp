/* GT PSP EBOOT 0x00105b00 - adapted operation */
#include "r2_call_ops.h"

typedef struct R2CallSavedArg
{
  u32 saved_arg;
} __attribute__((aligned(16))) R2CallSavedArg;

void r2_call_00105b00_op(u32 arg, u32 arg_b)
{
  R2CallSavedArg saved;
  void *ref;
  saved.saved_arg = arg;
  /* Keep the saved argument in a 16-byte aligned slot: the 002ee6f0 callee
     chain runs 0034a734, whose VFPU quad stores require 16-byte SP alignment. */
  __asm__ __volatile__("" : : "m" (saved));
  ref = r2_fn_002ee6f0(arg_b);
  r2_fn_00105af0(saved.saved_arg, ref);
  return;
}
