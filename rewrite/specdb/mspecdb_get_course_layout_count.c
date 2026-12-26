/* GT PSP EBOOT 0x0003ca0c - Read the layout count from a course cinf file. */
#include "specdb.h"

void mspecdb_get_course_layout_count(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char name[64];
        char path[128];
        GtSpecFileDesc stat_desc;
        GtSpecFileDesc load_desc;
        u64 code;
        const char *race_name;
        u32 result = 0;

        code = mspecdb_helper_37950((GT_PTR32(void) *)argv);
        race_name = spec_race_ctx_name_from_code((u32) code, (u32) (code >> 32));
        gt_snprintf(name, 0x40, "%s", race_name);
        gt_sprintf(path, "crs/%s.cinf", name);
        gt_file_desc_init(&stat_desc);
        gt_file_desc_init(&load_desc);
        gt_file_desc_stat(&stat_desc, path);
        if (stat_desc.field_00 == 0) {
            gt_file_desc_load(&load_desc, path, 1);
            if (load_desc.field_00 == 0) {
                specdb_cinf_parse(GT_LOAD_P(u8, load_desc.buffer));
                result = specdb_cinf_read(GT_LOAD_P(u8, load_desc.buffer));
                gt_free(GT_LOAD_P(u8, load_desc.buffer));
            }
        }
        specdb_ret_int(ret, result);
    }
}
