/* GT PSP EBOOT 0x0001889c - build per-maker car count HAnyData. */
#include "gtgarage.h"

extern const char s_HAnyData_00495200[];

extern void FUN_0027d3f4(GtHValue *out); /* 0x0027d3f4 */

GtHValue *car_collection_new_script(GtHValue *out, GtCarCollectionData *c, u32 flag_word)
{
    u8 flag = (u8) flag_word;
    s32 rows;
    s32 i;
    u32 o1;
    u32 o2;
    const char *name;
    GtHValue str;
    GtHValue key;
    GtHValue val;
    GtHValue newval;
    u8 tag[4];
    s32 sum;
    s32 any;
    u32 j;
    GtCarCollectionRecord *rec;

    tag[0] = tag[1] = tag[2] = tag[3] = 0;
    FUN_0027d3f4(out);
    rows = c->record_count;
    for (i = 0; i < rows; ++i) {
        rec = GT_LOAD_P(CarCollectionRecord, c->records) + i;
        sum = 0;
        any = 0;
        for (j = 0; j < 32; ++j) {
            u32 cnt = rec->colours[j] & 0x0f;
            if (cnt != 0) {
                sum += (s32)cnt;
                any = 1;
                if (flag != 0) {
                    sum = 1;
                    break;
                }
            }
        }
        if (!any)
            continue;
        o1 = 0;
        o2 = 0;
        (void)FUN_0012cebc(rec->car_id, 0, &o1, &o2);
        name = FUN_001288b8(o2);
        FUN_00381eb8(&str, name, tag);
        gt_hvalue_from_string(&key, &str);
        {
            if (GT_LOAD_P(GtHObject, str.object) != 0) {
                if ((u8 *)GT_LOAD_P(GtHObject, str.object) - 0xC != (u8 *)DAT_00570fd0 &&
                    FUN_0035c804((u8 *)GT_LOAD_P(GtHObject, str.object) - 4, 0xffffffffu) < 1)
                    FUN_0038142c((u8 *)GT_LOAD_P(GtHObject, str.object) - 0xC, tag);
            }
        }
        if (GT_LOAD_P(GtHObject, out->object) == 0)
            gt_hvalue_throw(s_HAnyData_00495200);
        if (GT_LOAD_FN(GtFn_GtHObjectVtbl_array_has, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, out->object)->vtbl)->array_has)(GT_LOAD_P(GtHObject, out->object), &key)) {
            GT_LOAD_FN(GtFn_GtHObjectVtbl_array_get, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, out->object)->vtbl)->array_get)(&val, GT_LOAD_P(GtHObject, out->object), &key);
            sum += GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, val.object)->vtbl)->to_int)(GT_LOAD_P(GtHObject, val.object));
            gt_hvalue_release(&val);
        }
        gt_hvalue_new_int(&newval, sum);
        GT_LOAD_FN(GtFn_GtHObjectVtbl_array_set, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, out->object)->vtbl)->array_set)(GT_LOAD_P(GtHObject, out->object), &key, &newval);
        gt_hvalue_release(&newval);
        gt_hvalue_release(&key);
    }
    return out;
}
