/* GT PSP EBOOT 0x002a2740 - initialise a container reader over a stream holder. */
#include "adhoc.h"

void adhoc_reader_ctor(GtAdhocReader *self, void *stream_slot)
{
    GtAdhocString *empty_slot GT_SLOT_INIT;
    u8 alloc_tmp[16];
    void *storage;

    gt_holder_copy_26de28(self, stream_slot);
    self->field_08 = 0;
    GT_STORE_P(self->tree_root , 0);
    GT_STORE_P(self->list_10 , &self->field_08);
    GT_STORE_P(self->list_14 , &self->field_08);
    self->field_18 = 0;
    GT_STORE_P(self->symbols_begin , 0);
    GT_STORE_P(self->symbols_end , 0);
    GT_STORE_P(self->symbols_cap , 0);
    storage = gt_alloc(0, 4);
    GT_STORE_P(self->symbols_begin , (GT_PTR32(GtAdhocString) *)storage);
    GT_STORE_P(self->symbols_end , (GT_PTR32(GtAdhocString) *)storage);
    GT_STORE_P(self->symbols_cap , (GT_PTR32(GtAdhocString) *)storage);
    empty_slot = gt_adhoc_empty_string;
    gt_string_vector_ctor_range(storage, 0, &empty_slot, alloc_tmp);
    if (empty_slot != 0 &&
        GT_STRING_REP(empty_slot) != gt_adhoc_empty_rep_00570fd0 &&
        gt_atomic_add((char *)empty_slot - 4, -1) < 1) {
        gt_string_rep_destroy(GT_STRING_REP(empty_slot), alloc_tmp);
    }
    GT_STORE_P(self->symbols_end , GT_LOAD_P(GT_PTR32(GtAdhocString), self->symbols_begin));
    self->version = 0x0C;
}
