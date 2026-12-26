/* GT PSP EBOOT 0x00018378 - MCarCollection script object destructor and free. */
#include "gtgarage.h"

extern char PTR_FUN_004ba450[];

void car_collection_delete(GtScriptObject *self, u32 value2, u32 value3)
{
  (void) value2;
    void *holder;

    GT_STORE_P(self->vtbl , (const void *)PTR_FUN_004ba450);
    holder = (void *)GT_LOAD_P(const void, self->holder);
    if (holder != 0) {
        GT_LOAD_FN(GtDeleteWithFn, *(GT_FNPTR32(GtDeleteWithFn) *) GT_LOAD_P(void, *(GT_PTR32(void) *)holder))(holder, (void *)GT_LOAD_P(void, self->engine), gt_ptr_from_u32(value3), 0.0f);
        GT_STORE_P(self->holder , 0);
        GT_STORE_P(self->engine , 0);
    }
    FUN_002740b0(self);
    gt_guest_delete(self);
    return;
}
