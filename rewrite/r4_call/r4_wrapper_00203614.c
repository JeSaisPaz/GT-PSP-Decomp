/* GT PSP EBOOT 0x00203614 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"
#include "../include/gt_fpu.h"

void r4_tgt_002035e4(void *object);

void r4_wrapper_00203614(float value, void *object)
{
    ((R4CallW13c *)object)->f_13c = gt_fpu_bits(value);
    r4_tgt_002035e4(object);
}
