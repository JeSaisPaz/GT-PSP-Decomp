/* 0x002C71C8: 64-bit module refcount used during savedata utility init/shutdown. */
#include "save.h"

void save_util_refcount(s32 mode, u32 arg)
{
    u32 lo, hi, carry;
    if (mode == 1 && arg == 0xFFFFu) {
        lo = gt_save_refcount_005731c0[0] + 1u;
        carry = lo < gt_save_refcount_005731c0[0] ? 1u : 0u;
        gt_save_refcount_005731c0[0] = lo;
        gt_save_refcount_005731c0[1] += carry;
        if (lo == 1u && gt_save_refcount_005731c0[1] == 0u)
            FUN_004395a8(gt_save_ref_holder_00573204);

        lo = gt_save_refcount_005731b8[0] + 1u;
        carry = lo < gt_save_refcount_005731b8[0] ? 1u : 0u;
        gt_save_refcount_005731b8[0] = lo;
        gt_save_refcount_005731b8[1] += carry;
        if (lo == 1u && gt_save_refcount_005731b8[1] == 0u)
            FUN_004395d8(gt_save_ref_holder_005731d0);
    } else if (mode == 0 && arg == 0xFFFFu) {
        hi = gt_save_refcount_005731b8[0] - 1u;
        carry = hi < gt_save_refcount_005731b8[0] ? 1u : 0u;
        gt_save_refcount_005731b8[1] = gt_save_refcount_005731b8[1] + carry - 1u;
        gt_save_refcount_005731b8[0] = hi;
        if (hi == 0u && gt_save_refcount_005731b8[1] == 0u)
            FUN_00439628(gt_save_ref_holder_005731d0);

        hi = gt_save_refcount_005731c0[0] - 1u;
        carry = hi < gt_save_refcount_005731c0[0] ? 1u : 0u;
        gt_save_refcount_005731c0[1] = gt_save_refcount_005731c0[1] + carry - 1u;
        gt_save_refcount_005731c0[0] = hi;
        if (hi == 0u && gt_save_refcount_005731c0[1] == 0u)
            FUN_00439638(gt_save_ref_holder_00573204);
    }
}
