/* GT PSP EBOOT 0x0003b508 - Build the car label object array for a race-set context. */
#include "specdb.h"

void *mspecdb_helper_get_car_label_list(GT_PTR32(void) *out_slot, void *rr_ctx, s32 count)
{
    u32 array;
    s32 n;

    n = count;
    if (n < 1)
        n = (s32)spec_race_ctx_entry_count(rr_ctx);
    spec_vm_array_create(out_slot, (u32)n);
    array = (u32)0;
    if (n != 0) {
        u64 out64[n];
        u32 out32[n];
        u32 ok;
        s32 i;
        ok = spec_car_spec_setup_code(rr_ctx, out64, out32, n, 0);
        if (ok != 0 && n > 0) {
            void *arr = spec_ptr_read((const u8 *)out_slot);
            for (i = 0; i < n; i++) {
                void *tmp GT_SLOT_INIT;
                u8 *elems = (u8 *)spec_ptr_read((const u8 *)arr + 0x14);
                specdb_make_object_48c18(&tmp, 0, (u32) (out64[i]), (u32) ((out64[i]) >> 32), out32[i]);
                spec_vm_assign_ref(elems + (u32)i * sizeof(GT_PTR32(void)), tmp);
                spec_vm_release_ref(&tmp);
            }
        }
        (void)array;
    }
    return out_slot;
}
