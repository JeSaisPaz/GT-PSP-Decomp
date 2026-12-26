/* GT PSP EBOOT 0x00043B38 - mrace_parameter_set_grid_list. */
#include "race.h"

void mrace_parameter_set_grid_list(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue array_value;
    RaceParameterHandle *h;
    GtHValueArray *array;
    GtHObject *element;
    s32 count;
    s32 i;
    u32 raw;

    (void)out;
    if (argc <= 0)
        return;
    gt_hobject_to_array(&array_value, argv);
    array = (GtHValueArray *)GT_LOAD_P(GtHObject, array_value.object);
    if (array == 0)
        gt_hvalue_throw(s_HArray_00498bf8);
    count = (s32)(GT_LOAD_P(GtHValue, array->end) - GT_LOAD_P(GtHValue, array->begin));
    {
        s32 n = count > 0 ? count : 0;
        u16 slots[n > 4 ? (u32)n : 4];
        for (i = 0; i < n; i++) {
            element = GT_LOAD_P(GtHObject, GT_LOAD_P(GtHValue, array->begin)[i].object);
            if (element == 0)
                gt_hvalue_throw(s_HObject_00498b80);
            raw = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, element->vtbl)->to_int)(element);
            slots[i] = (u16)(((raw & 0xffu) << 8) | ((raw >> 8) & 0xffu));
        }
        for (i = n; i < 4; i++)
            slots[i] = 0;
        adhoc_as_class_00043008(&self, ctx);
        if (GT_LOAD_P(GtHObject, self.object) == 0)
            gt_hvalue_throw(s_MRaceParameter_00498bbc);
        h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
        gt_hvalue_release(&self);
        race_parameter_set_grid_list(h, slots);
    }
    gt_hvalue_release(&array_value);
}
