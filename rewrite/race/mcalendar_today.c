/* GT PSP EBOOT 0x00016208 - mcalendar_today. */
#include "race.h"

u32 mcalendar_today(GtHValue *out, GtAdhocContext *ctx, s32 argc)
{
    GtHValue self;
    GtHValue result;
    GtHValue temp;
    GtHValue key;
    GtHValue value;
    CalendarData *cal;
    s32 year = 0;
    u32 month = 0;
    u32 day = 0;
    u8 tag = 0;

    if (argc == 0) {
        adhoc_as_class_00013fcc(&self, ctx);
        if (GT_LOAD_P(GtHObject, self.object) == 0)
            gt_hvalue_throw(s_MCalendar_00494d6c);
        cal = core_accessors_00013a54((MCalendar *)GT_LOAD_P(GtHObject, self.object));
        gt_hvalue_release(&self);

        calendar_split_today_0001399c(cal, &year, &month, &day);
        gt_hvalue_new_assoc_0027d3f4(&result);
        if (GT_LOAD_P(GtHObject, result.object) == 0)
            gt_hvalue_throw((const char *)&DAT_00494e8c);

        gt_hstring_new(&temp, (const char *)&DAT_00494e94, &tag);
        gt_hvalue_from_string(&key, &temp);
        gt_hvalue_new_int(&value, year);
        GT_LOAD_FN(GtFn_GtHObjectVtbl_array_set, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, result.object)->vtbl)->array_set)(GT_LOAD_P(GtHObject, result.object), &key, &value);
        gt_hvalue_release(&value);
        gt_hvalue_release(&key);
        gt_hstring_release_object(GT_LOAD_P(GtHObject, temp.object), &tag);

        gt_hstring_new(&temp, s_month_00494e9c, &tag);
        gt_hvalue_from_string(&key, &temp);
        gt_hvalue_new_int(&value, (s32)month);
        GT_LOAD_FN(GtFn_GtHObjectVtbl_array_set, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, result.object)->vtbl)->array_set)(GT_LOAD_P(GtHObject, result.object), &key, &value);
        gt_hvalue_release(&value);
        gt_hvalue_release(&key);
        gt_hstring_release_object(GT_LOAD_P(GtHObject, temp.object), &tag);

        gt_hstring_new(&temp, (const char *)&DAT_00494ea4, &tag);
        gt_hvalue_from_string(&key, &temp);
        gt_hvalue_new_int(&value, (s32)day);
        GT_LOAD_FN(GtFn_GtHObjectVtbl_array_set, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, result.object)->vtbl)->array_set)(GT_LOAD_P(GtHObject, result.object), &key, &value);
        gt_hvalue_release(&value);
        gt_hvalue_release(&key);
        gt_hstring_release_object(GT_LOAD_P(GtHObject, temp.object), &tag);

        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        return gt_hvalue_release(&result);
    }
    else {
        gt_holder_copy_00272aac(&result, &DAT_004f2ed8);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        return gt_hvalue_release(&result);
    }
}
