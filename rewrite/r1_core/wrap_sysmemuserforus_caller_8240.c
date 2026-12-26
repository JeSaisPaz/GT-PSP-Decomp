/* GT PSP EBOOT 0x00018240 - build a temporary row for a wrapped value and insert/release it. */
#include "r1_core.h"

GtObjectPrefix *wrap_sysmemuserforus_caller_8240(GtObjectPrefix *owner, u32 value)
{
    GT_PTR32(void) local[4];
    void *target;
    GtCoreBuiltRow *row;
    u32 size;

    target = core_wrap_serve_ret_00017bf4(value);
    size = core_size_of_00016a44(target);
    core_buffer_build_002910d0(local, 0u, size, 0x10u);
    row = (GtCoreBuiltRow *)GT_LOAD_P(void, local[0]);
    core_buffer_apply_000170d8(target, row->field_14);
    core_insert_ref_00272abc(owner, local);
    core_release_slot_002579ec(local);
    return owner;
}
