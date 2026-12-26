/* GT PSP EBOOT 0x0025e908 - append source positions of the frame's control stack to a message. */
#include "adhoc.h"

void adhoc_frame_notify_error(GtAdhocThread *f, char *message)
{
    GT_PTR32(GtAdhocControlEntry) *begin;
    GT_PTR32(GtAdhocControlEntry) *pos;
    GtAdhocErrorInfo info;

    info.line = 0;
    GT_STORE_P(info.code , 0);
    info.field_08 = 0;
    begin = GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_begin);
    pos = GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end);
    while (pos != begin) {
        GtAdhocControlEntry *entry;
        GtAdhocString *text GT_SLOT_INIT;
        u8 alloc_tmp[16];

        pos = pos - 1;
        entry = GT_LOAD_P(GtAdhocControlEntry, *pos);
        if (GT_LOAD_FN(GtFn_GtAdhocFrameEntryVtbl_describe, GT_LOAD_P(const GtAdhocFrameEntryVtbl, entry->vtbl)->describe)(entry, &info) != 0) {
            text = 0;
            gt_frame_error_info_0028f500((GT_PTR32(GtAdhocString) *) &text, &info);
            gt_trace_append_002727ec(message, s__s__d__004ac360, text, info.line);
            gt_string_drop_cow(text, alloc_tmp);
        }
    }
}
