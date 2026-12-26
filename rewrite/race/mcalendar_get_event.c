/* GT PSP EBOOT 0x000153E8 - mcalendar_get_event. */
#include "race.h"

void mcalendar_get_event(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue value;
    GtHValue string_holder;
    GtHValue temp_int;
    GtHValue temp_str;
    CalendarData *cal;
    CalendarEvent *event;
    GtHValueArray *array;
    GtHObject *arg;
    const char *name;
    const char *text;
    char date_buf[0x80];
    u64 long_value;
    u32 day;
    u8 kind;
    u8 subtype;
    u8 tag = 0;

    if (argc <= 0)
        return;
    adhoc_as_class_00013fcc(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MCalendar_00494d6c);
    cal = core_accessors_00013a54((MCalendar *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    arg = GT_LOAD_P(GtHObject, argv[0]);
    if (arg == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    day = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_int)(arg);
    event = calendar_event_at_00013dd0(cal, (s32)day);
    if (event != 0) {
        name = calendar_event_name_00013934(event);
        if (name != 0) {
            gt_harray_new(&result);
            if (GT_LOAD_P(GtHObject, result.object) == 0)
                gt_hvalue_throw(s_HArray_00494ea8);
            array = (GtHValueArray *)GT_LOAD_P(GtHObject, result.object);

            name = calendar_event_name_00013934(event);
            gt_hstring_new(&string_holder, name, &tag);
            gt_hvalue_from_string(&value, &string_holder);
            if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
            else {
                if (GT_LOAD_P(GtHValue, array->end) != 0)
                    gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
            }
            gt_hvalue_release(&value);
            gt_hstring_release_object(GT_LOAD_P(GtHObject, string_holder.object), &tag);

            kind = event->kind;
            if (kind == 2) {
                gt_hvalue_new_int(&value, (s32)event->day);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                gt_hvalue_new_int(&value, (s32)event->subtype);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                gt_hvalue_new_int(&value, (s32)event->field_06);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                gt_hvalue_new_int(&value, (s32)event->field_07);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                if (event->value_08 == 0x481907ffu) {
                    gt_hstring_new(&string_holder, (const char *)&DAT_00483df8, &tag);
                }
                else {
                    fn_format_event_date_002ba090(event->value_08, date_buf, 0x80);
                    gt_hstring_new(&string_holder, date_buf, &tag);
                }
                gt_hvalue_from_string(&value, &string_holder);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                gt_hstring_release_object(GT_LOAD_P(GtHObject, string_holder.object), &tag);
            }
            else if (kind == 3) {
                gt_hvalue_new_int(&value, (s32)event->day);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                long_value = calendar_event_value_0012c0c0(event->value_10);
                gt_hvalue_new_long_00259ee8(&value, gt_ptr_from_u32(0), (u32) long_value, (u32) (long_value >> 32));
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                gt_hvalue_new_int(&value, (s32)event->payload.course.flags);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                long_value = calendar_event_value_tagged_0012c0b0(event->payload.course.pair1_low);
                gt_hvalue_new_long_00259ee8(&value, gt_ptr_from_u32(0), (u32) long_value, (u32) (long_value >> 32));
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                subtype = event->subtype;
                text = calendar_text_lookup_0031c968(&DAT_004dea9c, subtype);
                gt_hstring_new(&string_holder, text, &tag);
                gt_hvalue_from_string(&value, &string_holder);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                gt_hstring_release_object(GT_LOAD_P(GtHObject, string_holder.object), &tag);
                gt_hvalue_new_int(&value, (s32)event->value_08);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                gt_hvalue_new_int(&value, (s32)event->field_0c);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                if (subtype == 3) {
                    gt_hvalue_new_int(&temp_int, (s32)event->payload.course.lap_limit);
                    if (GT_LOAD_P(GtHObject, temp_int.object) == 0)
                        gt_hvalue_throw((const char *)&DAT_00494eb0);
                    GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, temp_int.object)->vtbl)->to_string)(&temp_str, GT_LOAD_P(GtHObject, temp_int.object));
                    gt_hstring_new(&string_holder, (const char *)GT_LOAD_P(GtHObject, temp_str.object), &tag);
                    gt_hvalue_from_string(&value, &string_holder);
                    if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                        gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                    else {
                        if (GT_LOAD_P(GtHValue, array->end) != 0)
                            gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                        GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                    }
                    gt_hvalue_release(&value);
                    gt_hstring_release_object(GT_LOAD_P(GtHObject, string_holder.object), &tag);
                    gt_hstring_release_object(GT_LOAD_P(GtHObject, temp_str.object), &tag);
                    gt_hvalue_release(&temp_int);
                }
                else {
                    fn_format_event_date_002ba090(event->payload.course.lap_limit, date_buf, 0x80);
                    gt_hstring_new(&string_holder, date_buf, &tag);
                    gt_hvalue_from_string(&value, &string_holder);
                    if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                        gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                    else {
                        if (GT_LOAD_P(GtHValue, array->end) != 0)
                            gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                        GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                    }
                    gt_hvalue_release(&value);
                    gt_hstring_release_object(GT_LOAD_P(GtHObject, string_holder.object), &tag);
                }
            }
            else if (kind == 1) {
                gt_hvalue_new_int(&value, (s32)event->day);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                text = calendar_text_lookup_0031c968(&DAT_004deaa4, event->subtype);
                gt_hstring_new(&string_holder, text, &tag);
                gt_hvalue_from_string(&value, &string_holder);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                gt_hstring_release_object(GT_LOAD_P(GtHObject, string_holder.object), &tag);
                long_value = calendar_event_value_0012c0c0(event->value_08);
                gt_hvalue_new_long_00259ee8(&value, gt_ptr_from_u32(0), (u32) long_value, (u32) (long_value >> 32));
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                gt_hvalue_new_int(&value, (s32)event->field_0c);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                gt_hvalue_new_int(&value, (s32)event->value_10);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                gt_hstring_new(&string_holder, event->payload.text, &tag);
                gt_hvalue_from_string(&value, &string_holder);
                if (GT_LOAD_P(GtHValue, array->end) == GT_LOAD_P(GtHValue, array->cap))
                    gt_harray_vector_insert_0038603c(&array->begin, GT_LOAD_P(GtHValue, array->end), &value);
                else {
                    if (GT_LOAD_P(GtHValue, array->end) != 0)
                        gt_harray_copy_elem_00257a78(GT_LOAD_P(GtHValue, array->end), &value);
                    GT_STORE_P(array->end , GT_LOAD_P(GtHValue, array->end) + 1);
                }
                gt_hvalue_release(&value);
                gt_hstring_release_object(GT_LOAD_P(GtHObject, string_holder.object), &tag);
            }
            if (out != &result)
                gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
            gt_hvalue_release(&result);
            return;
        }
    }
    gt_holder_copy_00272aac(&value, &DAT_004f2ed8);
    if (out != &value)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, value.object));
    gt_hvalue_release(&value);
}
