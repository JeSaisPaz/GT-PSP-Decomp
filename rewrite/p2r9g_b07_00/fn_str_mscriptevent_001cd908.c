/* GT PSP EBOOT 0x001cd908 - per-frame update of a scrolling list of text items */
#include "p2r9g_b07_00.h"

#define IDX(i) ((void *) (__INTPTR_TYPE__) (i))

/* append index to the int vector of *list, creating the list object on first use */
static void append_index(GT_PTR32(u8) *list, GT_PTR32(u8) *created, GT_PTR32(u8) *boxed, s32 index)
{
  u8 *owner = GT_LOAD_P(u8, *list);
  IntList_001cd908 *items;
  u32 *end;
  if (owner == 0)
  {
    FUN_00294a70(created);
    FUN_70d5_00257ad8(list, (u32) (__UINTPTR_TYPE__) GT_LOAD_P(u8, *created));
    FUN_002579ec(created);
    owner = GT_LOAD_P(u8, *list);
    if (owner == 0)
      FUN_00257b7c(gen_str_004a2a44);
  }
  items = (IntList_001cd908 *) (owner + 0x14);
  FUN_70d5_00281b1c(boxed, (u32) index);
  end = GT_LOAD_P(u32, items->end_4);
  if (end == GT_LOAD_P(u32, items->capacity_8))
  {
    fn_str_vector_m_insert_aux_0038603c(items, end, boxed);
  }
  else
  {
    if (end != 0)
    {
      FUN_00272abc(end, boxed);
      end = GT_LOAD_P(u32, items->end_4);
    }
    GT_STORE_P(items->end_4, end + 1);
  }
  FUN_002579ec(boxed);
}

/* hand the collected list to the script as an event argument */
static void send_list(Arg1Object_4a082b *queue, Arg0Object_1c886d *value, void *key, GT_PTR32(u8) *list,
                      GT_PTR32(u8) *event, GT_PTR32(u8) *message, s32 code)
{
  Message_001cd908 *view;
  u8 *holder;
  FUN_00294c1c(event, 1);
  view = GT_LOAD_P(Message_001cd908, *event);
  holder = GT_LOAD_P(u8, view->holder_14);
  if (holder != (u8 *) list)
    FUN_70d5_00257ad8(holder, (u32) (__UINTPTR_TYPE__) GT_LOAD_P(u8, *list));
  FUN_0019897c(message, queue, value, key, event);
  view = GT_LOAD_P(Message_001cd908, *message);
  if (view == 0)
    FUN_00257b7c(gen_str_004a2a4c);
  view->s32_18 = code;
  FUN_0017383c(queue->u32_14, message);
  FUN_002579ec(message);
  FUN_002579ec(event);
}

void fn_str_mscriptevent_001cd908(Arg0Object_1c886d *value, Arg1Object_4a082b *value2)
{
  GT_PTR32(u8) box0;
  GT_PTR32(u8) box4;
  GT_PTR32(u8) box8;
  GT_PTR32(u8) created12;
  GT_PTR32(u8) box16;
  GT_PTR32(u8) created20;
  GT_PTR32(u8) box24;
  GT_PTR32(u8) created28;
  GT_PTR32(u8) list32;
  GT_PTR32(u8) list36;
  GT_PTR32(u8) event40;
  GT_PTR32(u8) event44;
  Entry_001cd908 *entry;
  const float *ratio;
  float scale;
  float step;
  float end_time;
  float offset;
  float lo;
  float hi;
  float span;
  float idx_width;
  float base;
  float scaled_end;
  float start;
  float target;
  float marker;
  float shown;
  float total;
  float shift;
  float origin;
  float pos;
  float w;
  float h;
  float shown_w;
  float shown_h;
  u32 flags;
  s32 active;
  s32 i;
  s32 num;
  s32 win_first;
  s32 win_last;
  s32 first;
  s32 last;
  s32 prev_first;
  s32 prev_last;

  active = FUN_00165330(value) != 0;
  if (value->s32_1a4 >= 0)
  {
    FUN_001ca820(value, value->s32_1a4);
    value->s32_1a4 = -1;
  }
  if ((s32) (__INTPTR_TYPE__) FUN_001ca170(value, (u32) value->s32_198) < 0)
    return;
  if (value->u8_1c4 != 0)
  {
    value->u8_1c4 = 0;
    for (i = value->s32_1b0; i <= value->s32_1b4; i++)
      FUN_001cae00(value, IDX(i), 0);
    value->s32_1b4 = -1;
    value->s32_1b0 = 0;
  }

  scale = FUN_001c9180(value);
  step = GenAddF(scale, value->f32_128);
  end_time = FUN_001c9910(value);
  offset = value->f32_134;
  offset = GenMulF(offset, FUN_001a4e94(value2));

  /* lay out the entries around the selected index */
  if (value->u32_188 != 0)
  {
    lo = GenMulF(step, (float) value->s32_198);
    span = FUN_001c99c0(value);
    win_first = value->s32_198;
    idx_width = FUN_001c99c0(value);
    hi = lo;
    num = 1;
  }
  else
  {
    ratio = &gen_arrfloat_00488de0[(value->u32_14c & 0x40) != 0 ? 0 : 3];
    win_first = 0;
    num = 0;
    lo = 0.0f;
    hi = 0.0f;
    span = 0.0f;
    idx_width = 0.0f;
    for (i = value->s32_198 - 1; i <= value->s32_198 + 1; i++, ratio++)
    {
      u32 entry_flags;
      float advance;
      if (FUN_001ca03c(value, IDX(i)) == 0)
        continue;
      entry = (Entry_001cd908 *) FUN_001ca1f4(value, IDX(i));
      entry_flags = entry->u32_20 & ~0x80000u;
      w = value->f32_158;
      h = value->f32_15c;
      entry->u32_20 = entry_flags;
      if (value->s32_1a0 < 0 && (value->u32_14c & 1) != 0)
      {
        float sx;
        float sy;
        if (active && i == value->s32_198)
          entry->u32_20 = entry_flags | 0x80000;
        sx = GenSubF(value->f32_138, 1.0f);
        sy = GenSubF(value->f32_13c, 1.0f);
        sx = GenMulF(sx, *ratio);
        sy = GenMulF(*ratio, sy);
        w = GenMulF(w, GenAddF(sx, 1.0f));
        h = GenMulF(h, GenAddF(sy, 1.0f));
      }
      shown_w = entry->f32_18;
      shown_h = entry->f32_1c;
      if (shown_w <= 0.0f)
        shown_w = value->f32_158;
      if (shown_h <= 0.0f)
        shown_h = value->f32_15c;
      if (w != shown_w)
        shown_w = FUN_001c97ec(w, shown_w, GenSubF(w, value->f32_158), offset, value);
      if (h != shown_h)
        shown_h = FUN_001c97ec(h, shown_h, GenSubF(h, value->f32_15c), offset, value);
      num++;
      entry->f32_1c = shown_h;
      entry->f32_18 = shown_w;
      if (num == 1)
      {
        win_first = i;
        lo = GenMulF(step, (float) i);
      }
      advance = FUN_001cbc94(value, IDX(i));
      if (i == value->s32_198)
      {
        hi = GenAddF(lo, span);
        idx_width = advance;
      }
      span = GenAddF(span, GenAddF(advance, value->f32_128));
    }
    if (num > 0)
      span = GenSubF(span, value->f32_128);
  }
  flags = value->u32_14c;
  win_last = num + win_first - 1;

  /* scroll target and the position that keeps the selection visible */
  base = GenAddF(GenMulF(step, (float) value->s32_198), GenMulF(scale, value->f32_140));
  start = GenAddF(hi, GenMulF(idx_width, value->f32_140));
  scaled_end = GenMulF(end_time, value->f32_140);
  target = GenSubF(scaled_end, base);
  marker = GenSubF(start, base);
  total = GenAddF(span, GenMulF(step, (float) ((s32) (__INTPTR_TYPE__) FUN_001ca0f8(value) - num)));
  if ((flags & 0xc) == 0)
  {
    if (end_time <= total)
    {
      target = GenSubF(scaled_end, start);
      if (0.0f < target)
        target = 0.0f;
      if (GenAddF(target, total) < end_time)
        target = GenSubF(end_time, total);
    }
    else
    {
      target = GenSubF(end_time, total);
      target = GenMulF(target, FUN_001c91f0(value));
    }
    marker = 0.0f;
  }
  if (value->s32_1a4 == -1)
  {
    value->s32_1a4 = -2;
    value->f32_190 = target;
    value->f32_18c = target;
    value->f32_194 = marker;
  }
  shown = value->f32_18c;
  if (target != value->f32_190)
  {
    float drift = GenSubF(value->f32_194, marker);
    value->f32_190 = target;
    shown = GenSubF(shown, drift);
    value->f32_18c = shown;
  }
  value->f32_194 = marker;
  if (target != shown)
  {
    float gap = GenSubF(shown, target);
    if (end_time < gap)
    {
      shown = GenAddF(target, end_time);
    }
    else if (gap < GenNegF(end_time))
    {
      shown = GenSubF(target, end_time);
    }
    else
    {
      shown = FUN_001c97ec(target, shown, value->f32_158, offset, value);
      flags = value->u32_14c;
    }
    value->f32_18c = shown;
  }
  shift = GenSubF(shown, marker);
  if ((flags & 4) == 0)
  {
    float negated = GenNegF(shift);
    FUN_00191064(negated, end_time, total, FUN_001c9180(value), value);
  }

  /* visible index range */
  value->s32_1b8 = value->s32_1b0;
  value->s32_1bc = value->s32_1b4;
  if (total < end_time)
  {
    value->s32_1b0 = 0;
    last = (s32) (__INTPTR_TYPE__) FUN_001ca0f8(value) - 1;
    origin = value->f32_124;
    first = 0;
    value->s32_1b4 = last;
  }
  else
  {
    float near;
    float far;
    float top;
    origin = value->f32_124;
    near = GenSubF(GenNegF(shift), origin);
    far = GenAddF(origin, GenSubF(end_time, shift));
    top = GenAddF(lo, span);
    if (lo < near)
    {
      if (top < near)
      {
        value->s32_1b0 = win_last + gt_fpu_trunc_w(GenDivF(GenSubF(near, top), step)) + 1;
        value->s32_1b4 = win_last + gt_fpu_trunc_w(GenDivF(GenSubF(far, top), step)) + 1;
      }
      else
      {
        value->s32_1b0 = win_first;
        value->s32_1b4 = win_last + gt_fpu_trunc_w(GenDivF(GenSubF(far, top), step)) + 1;
      }
    }
    else if (top < far)
    {
      value->s32_1b0 = win_first - gt_fpu_trunc_w(GenDivF(GenSubF(lo, near), step)) - 1;
      value->s32_1b4 = win_last + gt_fpu_trunc_w(GenDivF(GenSubF(far, top), step)) + 1;
    }
    else if (far < lo)
    {
      value->s32_1b0 = win_first - gt_fpu_trunc_w(GenDivF(GenSubF(lo, near), step)) - 1;
      value->s32_1b4 = win_first - gt_fpu_trunc_w(GenDivF(GenSubF(lo, far), step)) - 1;
    }
    else
    {
      value->s32_1b4 = win_last;
      value->s32_1b0 = win_first - gt_fpu_trunc_w(GenDivF(GenSubF(lo, near), step)) - 1;
    }
    if ((value->u32_14c & 4) == 0)
    {
      s32 count;
      if (value->s32_1b0 < 0)
        value->s32_1b0 = 0;
      first = value->s32_1b0;
      count = (s32) (__INTPTR_TYPE__) FUN_001ca0f8(value);
      last = value->s32_1b4;
      if (last >= count)
      {
        last = count - 1;
        value->s32_1b4 = last;
      }
    }
    else
    {
      first = value->s32_1b0;
      last = value->s32_1b4;
    }
  }

  /* draw the visible entries */
  pos = GenAddF(GenAddF(shift, GenMulF(step, (float) first)), origin);
  for (i = first; i <= last; i++)
  {
    float a;
    float b;
    float s;
    if (FUN_001ca03c(value, IDX(i)) != 0)
    {
      if (i < value->s32_198 - 1 || value->s32_198 + 1 < i)
      {
        entry = (Entry_001cd908 *) FUN_001ca1f4(value, IDX(i));
        shown_w = entry->f32_18;
        w = value->f32_158;
        h = value->f32_15c;
        shown_h = entry->f32_1c;
        if (shown_w <= 0.0f)
          shown_w = w;
        if (shown_h <= 0.0f)
          shown_h = h;
        if (shown_w != w)
          shown_w = FUN_001c97ec(w, shown_w, GenSubF(w, w), offset, value);
        if (shown_h != h)
          shown_h = FUN_001c97ec(h, shown_h, GenSubF(h, value->f32_15c), offset, value);
        entry->f32_18 = shown_w;
        entry->u32_20 &= ~0x80000u;
        entry->f32_1c = shown_h;
      }
      if (value->u32_188 != 0 && i == value->s32_198)
      {
        a = FUN_001c9978(value);
        b = FUN_001c96ac(value);
        a = GenSubF(a, b);
        s = FUN_001c920c(value);
        FUN_001c9738(pos, GenMulF(a, s), value);
        pos = GenAddF(pos, FUN_001c99c0(value));
      }
      a = FUN_001c9978(value);
      b = FUN_001cbc5c(value, IDX(i));
      a = GenSubF(a, b);
      s = FUN_001c920c(value);
      FUN_001caf8c(pos, GenMulF(a, s), value, IDX(i));
      a = FUN_001cbc94(value, IDX(i));
      pos = GenAddF(pos, GenAddF(a, value->f32_128));
      last = value->s32_1b4;
    }
    else if (value->u32_188 != 0 && i == value->s32_198)
    {
      a = FUN_001c9978(value);
      b = FUN_001c96ac(value);
      a = GenSubF(a, b);
      s = FUN_001c920c(value);
      FUN_001c9738(pos, GenMulF(a, s), value);
      last = value->s32_1b4;
    }
  }

  /* notify entries that entered or left the visible range */
  FUN_002943d8(&list32, gen_arrs32_004f2ed8);
  FUN_002943d8(&list36, gen_arrs32_004f2ed8);
  first = value->s32_1b0;
  last = value->s32_1b4;
  prev_first = value->s32_1b8;
  for (i = first; i <= last; i++)
  {
    if (i >= prev_first && i <= value->s32_1bc)
    {
      s32 state = (s32) (__INTPTR_TYPE__) FUN_001cb7c8(value, IDX(i));
      if (state > 0)
      {
        state--;
        if (state == 0)
          append_index(&list36, &created28, &box24, i);
        FUN_001ca964(value, IDX(i), (u32) state);
        last = value->s32_1b4;
        prev_first = value->s32_1b8;
      }
    }
    else if (FUN_001cbbac(value, IDX(i)) == 0)
    {
      FUN_001cae00(value, IDX(i), 1);
      FUN_001ca964(value, IDX(i), 0);
      if (FUN_001cb924(value, IDX(i)) != 0 && FUN_001cb874(value, IDX(i)) != 0)
        append_index(&list32, &created20, &box16, i);
      last = value->s32_1b4;
      prev_first = value->s32_1b8;
    }
  }
  prev_last = value->s32_1bc;
  for (i = prev_first; i <= prev_last; i++)
  {
    if ((i < value->s32_1b0 || value->s32_1b4 < i) && FUN_001cbbac(value, IDX(i)) != 0)
    {
      FUN_001cae00(value, IDX(i), 0);
      FUN_001ca964(value, IDX(i), 0);
      if (FUN_001cb924(value, IDX(i)) != 0 && FUN_001cb874(value, IDX(i)) != 0)
        append_index(&list32, &created12, &box8, i);
      prev_last = value->s32_1bc;
    }
  }

  if (value->s32_180 != 0 && GT_LOAD_P(u8, list32) != 0)
    send_list(value2, value, &value->s32_180, &list32, &event40, &event44, 10);
  if (value->u32_17c != 0 && GT_LOAD_P(u8, list36) != 0)
    send_list(value2, value, &value->u32_17c, &list36, &event44, &event40, 20);
  if (value->u32_184 != 0 && value->s32_198 != value->s32_19c)
  {
    Message_001cd908 *view;
    u8 *holder;
    FUN_00294c1c(&event40, 2);
    view = GT_LOAD_P(Message_001cd908, event40);
    holder = GT_LOAD_P(u8, view->holder_14);
    FUN_70d5_00281b1c(&box4, (u32) value->s32_198);
    if (holder != (u8 *) &box4)
      FUN_70d5_00257ad8(holder, (u32) (__UINTPTR_TYPE__) GT_LOAD_P(u8, box4));
    FUN_002579ec(&box4);
    view = GT_LOAD_P(Message_001cd908, event40);
    holder = GT_LOAD_P(u8, view->holder_14) + 4;
    FUN_70d5_00281b1c(&box0, (u32) value->s32_19c);
    if (holder != (u8 *) &box0)
      FUN_70d5_00257ad8(holder, (u32) (__UINTPTR_TYPE__) GT_LOAD_P(u8, box0));
    FUN_002579ec(&box0);
    value->s32_19c = value->s32_198;
    FUN_0019897c(&event44, value2, value, &value->u32_184, &event40);
    FUN_0017383c(value2->u32_14, &event44);
    FUN_002579ec(&event44);
    FUN_002579ec(&event40);
  }
  FUN_002579ec(&list36);
  FUN_002579ec(&list32);
}
