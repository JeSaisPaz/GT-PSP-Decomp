/* GT PSP EBOOT 0x00298998 - load an .adc container from a memory string into HCode. */
#include "adhoc.h"

u32 adhoc_load_string(void *unused, void *out_code_slot, void *string_arg)
{
    GtAdhocStream *stream GT_SLOT_INIT;
    GtAdhocCode *code;
    GtAdhocCode *holder GT_SLOT_INIT;
    GtAdhocCode *tmp_holder GT_SLOT_INIT;
    GtAdhocReader reader;
    u8 header[8];
    u32 version;
    u32 size;

    (void)unused;
    gt_stringstream_new(&stream, string_arg);
    adhoc_reader_ctor(&reader, &stream);
    adhoc_stream_read(&reader, header, 8);
    if (gt_memcmp(header, s_ADCH_004ae668, 4) == 0) {
        version = gt_parse_uint((const char *)(header + 4), 0, 10);
        if ((s32)version > 8)
            adhoc_read_symbol_table(&reader);
        code = (GtAdhocCode *)gt_alloc(0x34, 4);
        adhoc_hcode_ctor(code, version);
        holder = code;
        gt_holder_copy_thunk2(&tmp_holder, &holder);
        if (out_code_slot != &tmp_holder)
            gt_holder_assign(out_code_slot, tmp_holder);
        gt_holder_release(&tmp_holder);
        code = GT_LOAD_P(GtAdhocCode, *(GT_PTR32(GtAdhocCode) *)out_code_slot);
        if (code == 0)
            gt_assert_fail(s_HCode_004ae588);
        adhoc_codeframe_parse(code, &reader);
    }

    GT_LOAD_FN(GtFn_GtAdhocStreamVtbl_destroy, GT_LOAD_P(const GtAdhocStreamVtbl, stream->vtbl)->destroy)(stream);
    gt_vector_destroy_str(GT_LOAD_P(GT_PTR32(GtAdhocString), reader.symbols_begin), GT_LOAD_P(GT_PTR32(GtAdhocString), reader.symbols_end));
    if (GT_LOAD_P(GT_PTR32(GtAdhocString), reader.symbols_begin) != 0) {
        size = (u32)((u8 *)GT_LOAD_P(GT_PTR32(GtAdhocString), reader.symbols_cap) - (u8 *)GT_LOAD_P(GT_PTR32(GtAdhocString), reader.symbols_begin));
        gt_free_257c54(GT_LOAD_P(GT_PTR32(GtAdhocString), reader.symbols_begin), (size >> 2) << 2, 4);
    }
    gt_tree_fini(&reader.field_04, GT_LOAD_P(void, reader.tree_root));
    gt_holder_release(&reader.stream);
    return gt_holder_release(&stream);
}
