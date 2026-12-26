// Cyrillic, from the same strokes. Letters that look like Latin ones are the Latin ones.
{0x410, [] { base('A'); }}, {0x412, [] { base('B'); }}, {0x415, [] { base('E'); }}, {0x417, [] { base('3'); }}, {0x41C, [] { base('M'); }}, {0x41D, [] { base('H'); }},
{0x41E, [] { base('O'); }}, {0x420, [] { base('P'); }}, {0x421, [] { base('C'); }}, {0x422, [] { base('T'); }}, {0x425, [] { base('X'); }}, {0x405, [] { base('S'); }},
{0x406, [] { base('I'); }}, {0x4C0, [] { base('I'); }}, {0x408, [] { base('J'); }},
{0x430, [] { base('a'); }}, {0x435, [] { base('e'); }}, {0x43E, [] { base('o'); }}, {0x440, [] { base('p'); }}, {0x441, [] { base('c'); }}, {0x445, [] { base('x'); }},
{0x455, [] { base('s'); }}, {0x456, [] { base('i'); }}, {0x458, [] { base('j'); }},
{0x401, [] { base('E'); mark(0x308, "Ё"); }}, {0x407, [] { base('I'); mark(0x308, "Ї"); }}, {0x451, [] { base('e'); mark(0x308, "ё"); }}, {0x457, [] { istem(); mark(0x308, "ї"); }},
{0x403, [] { base(0x413); mark(0xB4, "Ѓ"); }}, {0x40C, [] { base(0x41A); mark(0xB4, "Ќ"); }}, {0x453, [] { base(0x433); mark(0xB4, "ѓ"); }}, {0x45C, [] { base(0x43A); mark(0xB4, "ќ"); }},
{0x419, [] { base(0x418); short_mark("Й"); }}, {0x40E, [] { base(0x423); short_mark("Ў"); }}, {0x439, [] { base(0x438); short_mark("й"); }}, {0x45E, [] { base(0x443); short_mark("ў"); }},

{0x413, [] { rect(bl, bl + SV("Г"), B, T); rect(bl + 40, br, T - SH("Г"), T); }},
{0x490, [] { rect(bl, bl + SV("Г"), B, T); rect(bl + 40, br, T - SH("Г"), T); rect(br - P("Ґ.w", 116), br, T - 50, bt); }},
{0x411, [] { rect(bl, bl + SV("Б"), B, T); rect(bl + 40, P("Б.r", 707), T - SH("Б"), T); soft_bowl("Б", bl + 40, br); }},
{0x42C, [] { rect(bl, bl + SV("Ь"), B, T); soft_bowl("Ь", bl + 40, br); }},
{0x42A, [] { double x = P("Ъ.x", 250); rect(x, x + SV("Ъ"), B, T); rect(bl, x + 40, T - SH("Ъ"), T); soft_bowl("Ъ", x + 40, br); }},
{0x42B, [] { rect(bl, bl + SV("Ы"), B, T); rect(br - SV("Ы"), br, B, T); soft_bowl("Ы", bl + 40, P("Ы.r", 720)); }},
{0x414, [] {
    double v = SV("Д"), h = SH("Д"), r = P("Д.r", 728), l = P("Д.l", 204), w = P("Д.foot", 116);
    rect(r - v, r, B, T); rect(l + 20, r, T - h, T); rect(bl, br, B, B + h);
    rect(bl, bl + w, bb, B + 50); rect(br - w, br, bb, B + 50);
    pen({{l + v / 2, T, 270, v}, {l + v / 2, P("Д.y", 480), 270, v}, {P("Д.x", 150), B + 50, P("Д.a", 245), v, 1}}, {arcs("arc_leg2", nullptr, .5, .5)});
}},
{0x41B, [] { double v = SV("Л"), l = P("Л.l", 133); rect(br - v, br, B, T); rect(l + 20, br, T - SH("Л"), T); el("Л", l, v, T, 420); }},
{0x409, [] { double v = SV("Љ"), l = P("Љ.l", 133), r = P("Љ.x", 739); rect(r - v, r, B, T); rect(l + 20, r, T - SH("Љ"), T); el("Љ", l, v, T, 420); soft_bowl("Љ", r - 40, br); }},
{0x40A, [] {
    double v = SV("Њ"), r = P("Њ.x", 744), h = SH("Њ"), y = P("Њ.y", 467);
    rect(bl, bl + v, B, T); rect(r - v, r, B, T); rect(bl + 40, r - 40, y - h, y); soft_bowl("Њ", r - 40, br);
}},
{0x418, [] { diagonal("И", SV("И"), T); }},
{0x41A, [] { kay("К", SV("К"), SH("К"), T, 415, 581, 460); }},
{0x416, [] { zhe("Ж", P("Ж.v", 112), SH("Ж"), T, 415); }},
{0x41F, [] { double v = SV("П"); rect(bl, bl + v, B, T); rect(br - v, br, B, T); rect(bl + 40, br - 40, T - SH("П"), T); }},
{0x423, [] { uarm("У", T, B, 172, 140); }},
{0x424, [] { double c = (bl + br) / 2 + P("Ф.dx", 0, 2), v = SV("Ф"); rect(c - v / 2, c + v / 2, B, bt); ring(bl, br, P("Ф.b", 42), P("Ф.t", 712), RV("Ф"), RH("Ф"), arcs("arc_ef", "Ф"), arcs("arc_ef", "Ф")); }},
{0x426, [] { double v = SV("Ц"), r = P("Ц.r", 789), h = SH("Ц"); rect(bl, bl + v, B, T); rect(r - v, r, B, T); rect(bl + 40, br, B, B + h); rect(br - P("Ц.w", 126), br, bb, B + 50); }},
{0x40F, [] { double v = SV("Џ"), h = SH("Џ"), c = (bl + br) / 2, w = P("Џ.w", 126); rect(bl, bl + v, B, T); rect(br - v, br, B, T); rect(bl + 40, br - 40, B, B + h); rect(c - w / 2, c + w / 2, bb, B + 50); }},
{0x427, [] { hook("Ч", SV("Ч"), RH("Ч"), T, 480, 194); }},
{0x428, [] { double v = P("Ш.v", 114); shaa("Ш", v, SH("Ш"), T, br); }},
{0x429, [] { double v = P("Ш.v", 114); shaa("Щ", v, SH("Щ"), T, P("Щ.r", 943)); rect(br - 200, br, B, B + SH("Щ")); rect(br - P("Щ.w", 116), br, bb, B + 50); }},
{0x404, [] {
    double v = RV("Є"), h = RH("Є"), x = P("Є.x", 440), y = P("Є.y", 398), hb = SH("Є");
    pen({{br - v / 2, P("Є.yu", 520), 90, v}, {x, bt - h / 2, 180, h}, {bl + v / 2, (bt + bb) / 2, 270, v}, {x, bb + h / 2, 0, h}, {br - v / 2, P("Є.yl", 260), 90, v}}, {Kend("Є"), Kcap("Є"), Kcap("Є"), Kend("Є")});
    rect(bl + 60, P("Є.r", 594), y - hb / 2, y + hb / 2);
}},
{0x42D, [] { mirrored(0x404); }},
{0x42E, [] { double v = SV("Ю"), h = SH("Ю"), y = P("Ю.y", 408), l = P("Ю.l", 333); rect(bl, bl + v, B, T); rect(bl + 40, l + 60, y - h / 2, y + h / 2); ring(l, br, bb, bt, RV("Ю"), RH("Ю"), Kcap("Ю"), Kcap("Ю")); }},
{0x42F, [] { mirrored('R'); }},
{0x402, [] {
    double v = SV("Ђ"), h = SH("Ђ"), x = P("Ђ.x", 330), t = P("Ђ.y", 467), xt = P("Ђ.xt", 700), hr = RH("Ђ"), vr = RV("Ђ");
    rect(x, x + v, B, T); rect(bl, P("Ђ.r", 767), T - h, T);
    double xb = P("Ђ.xb", 690), xe = P("Ђ.end", 522), up = P("Ђ.up", 25);
    pen({{x + 40, t - h / 2, 0, h}, {xt, t - h / 2, 0, h}, {br - vr / 2, P("Ђ.yc", 220), 270, vr}, {xb, bb + hr / 2, 180, hr}, {xe, bb + hr / 2 + up, 180 - even(xb - xe, up), hr, 2}}, {arcs("arc_soft", "Ђ"), arcs("arc_soft", "Ђ"), arcs("arc_soft", "Ђ"), arcs("arc_sz", nullptr, .5, .5)});
}},
{0x40B, [] {
    double v = SV("Ћ"), x = P("Ђ.x", 330), t = P("Ћ.y", 486), hr = RH("Ћ");
    rect(x, x + v, B, T); rect(bl, P("Ђ.r", 767), T - SH("Ћ"), T);
    pen({{x + v - 35, P("Ћ.j", 350, 25), P("Ћ.ja", 45, 8), P("Ћ.jt", 90 * heavy, 12), 2}, {P("Ћ.xt", 700), t - hr / 2, 0, hr}, {br - v / 2, P("Ћ.yc", 310), 270, v}, {br - v / 2, B, 270, v}}, {arcs("arc_arch_l", nullptr, .6, .6), arcs("arc_arch_r", "Ћ")});
}},

{0x433, [] { rect(bl, bl + sv("г"), B, X); rect(bl + 40, br, X - P("г.h", 100), X); }},
{0x491, [] { rect(bl, bl + sv("г"), B, X); rect(bl + 40, br, X - P("г.h", 100), X); rect(br - P("ґ.w", 100), br, X - 50, bt); }},
{0x431, [] {
    double v = rv("б"), h = rh("б"), a = P("б.a", 8, 5);
    ring(bl, br, bb, P("б.t", 604), v, h, Klow("б"), Klow("б"));
    pen({{bl + v / 2, (bb + 604) / 2, 90, v}, {bl + v / 2, P("б.y", 400), 90, v}, {P("б.r", 530), bt - h / 2, a, h, 2}}, {arcs("arc_be", nullptr, .6, .6)});
}},
{0x432, [] {
    double v = sv("в"), h = P("в.h", 90), y = P("в.y", 295), vr = P("в.v", 105);
    rect(bl, bl + v, B, X);
    K o = arcs("arc_ve"), w = arcs("arc_waist", "в", .6, .6);
    cap2(h, vr, bl + 40, P("в.r", 583), y - h / 2, X, P("в.xu", 440), P("в.xuw", 420, 40), (y + X) / 2 + P("в.yu", 0, 40), o, w);
    cap2(h, vr, bl + 40, br, B, y + h / 2, P("в.xlw", 440, 40), P("в.xl", 450), (y + B) / 2 + P("в.yl", 0, 40), w, o);
}},
{0x434, [] {
    double v = P("д.v", 100), h = P("д.h", 90), r = P("д.r", 620), l = P("д.l", 161), w = P("д.foot", 100);
    rect(r - v, r, B, X); rect(l + 20, r, X - h, X); rect(bl, br, B, B + h);
    rect(bl, bl + w, bb, B + 50); rect(br - w, br, bb, B + 50);
    pen({{l + v / 2, X, 270, v}, {l + v / 2, P("д.y", 350), 270, v}, {P("д.x", 130), B + 50, P("д.a", 245), v, 1}}, {arcs("arc_leg2", nullptr, .5, .5)});
}},
{0x436, [] { zhe("ж", P("ж.v", 100), P("ж.h", 90), X, 310); }},
{0x437, [] {
    double v = rv("з"), h = rh("з"), y = P("з.y", 300), hm = P("з.mid", 90), xm = P("з.xm", 360, 25);
    pen({{P("з.l", 52) + v / 2, P("з.yu", 414), 90, v}, {P("з.x", 320), bt - h / 2, 0, h}, {P("з.r", 575) - v / 2, P("з.y1", 440), 270, v}, {xm, y, 180, hm}, {P("з.b", 183), y, 180, hm}}, {Klend("з"), Klend("з"), arcs("arc_ze")});
    pen({{P("з.b", 183), y, 0, hm}, {xm, y, 0, hm}, {br - v / 2, P("з.y2", 145), 270, v}, {P("з.x2", 310), bb + h / 2, 180, h}, {bl + v / 2, P("з.yl", 189), 90, v}}, {arcs("arc_ze"), arcs("arc_ze"), Klend("з")});
}},
{0x438, [] { diagonal("и", sv("и"), X); }},
{0x43A, [] { kay("к", sv("к"), P("к.h", 95), X, 310, 475, 340); }},
{0x43B, [] { double v = P("л.v", 104), l = P("л.l", 111); rect(br - v, br, B, X); rect(l + 20, br, X - P("л.h", 95), X); el("л", l, v, X, 300); }},
{0x459, [] { double v = P("љ.v", 104), l = P("љ.l", 111), r = P("љ.x", 589); rect(r - v, r, B, X); rect(l + 20, r, X - P("л.h", 95), X); el("љ", l, v, X, 300); low_bowl("љ", r - 40, br); }},
{0x45A, [] {
    double v = P("њ.v", 104), r = P("њ.x", 589), h = P("њ.h", 90), y = P("soft_low_t", 357);
    rect(bl, bl + v, B, X); rect(r - v, r, B, X); rect(bl + 40, r - 40, y - h, y); low_bowl("њ", r - 40, br);
}},
{0x43C, [] {
    double v = P("м.v", 97), xt = P("м.x", 225), a = P("м.a", 110) / 2, c = (bl + br) / 2 + P("м.dx", 0, 2), yi = B + P("м.in", 120), ys = P("м.ys", 480);
    poly({{bl, B}, {bl, X}, {xt, X}, {c, yi}, {bl + br - xt, X}, {br, X}, {br, B}, {br - v, B}, {br - v, ys}, {c + a, B}, {c - a, B}, {bl + v, ys}, {bl + v, B}});
}},
{0x43D, [] { double v = sv("н"), y = P("н.y", 300), h = P("н.h", 95); rect(bl, bl + v, B, X); rect(br - v, br, B, X); rect(bl + 40, br - 40, y - h / 2, y + h / 2); }},
{0x43F, [] { double v = sv("п"); rect(bl, bl + v, B, X); rect(br - v, br, B, X); rect(bl + 40, br - 40, X - P("п.h", 95), X); }},
{0x442, [] { double c = (bl + br) / 2 + P("т.dx", 0, 2), v = sv("т"); rect(bl, br, X - P("т.h", 97), X); rect(c - v / 2, c + v / 2, B, X - 20); }},
{0x443, [] { uarm("у", X, bb, 170, 125); }},
{0x444, [] {
    double c = (bl + br) / 2 + P("ф.dx", 0, 2), v = P("ф.v", 106);
    rect(c - v / 2, c + v / 2, bb, bt);
    bowl("ф", c + v / 2, br, P("ф.b", -31), P("ф.t", 602), false);
    bowl("ф", -c + v / 2, -bl, P("ф.b", -31), P("ф.t", 602), true);
}},
{0x446, [] { double v = sv("ц"), r = P("ц.r", 633), h = P("ц.h", 95); rect(bl, bl + v, B, X); rect(r - v, r, B, X); rect(bl + 40, br, B, B + h); rect(br - P("ц.w", 112), br, bb, B + 50); }},
{0x45F, [] { double v = sv("џ"), h = P("џ.h", 95), c = (bl + br) / 2, w = P("џ.w", 117); rect(bl, bl + v, B, X); rect(br - v, br, B, X); rect(bl + 40, br - 40, B, B + h); rect(c - w / 2, c + w / 2, bb, B + 50); }},
{0x447, [] { hook("ч", P("ч.v", 104), P("ч.h", 95), X, 350, 142); }},
{0x448, [] { shaa("ш", P("ш.v", 103), P("ш.h", 90), X, br); }},
{0x449, [] { shaa("щ", P("ш.v", 103), P("ш.h", 90), X, P("щ.r", 744)); rect(br - 150, br, B, B + P("ш.h", 90)); rect(br - P("щ.w", 98), br, bb, B + 50); }},
{0x44C, [] { rect(bl, bl + P("ь.v", 104), B, X); low_bowl("ь", bl + 40, br); }},
{0x44A, [] { double x = P("ъ.x", 192), v = P("ь.v", 104); rect(x, x + v, B, X); rect(bl, x + 40, X - P("ъ.h", 95), X); low_bowl("ъ", x + 40, br); }},
{0x44B, [] { double v = P("ь.v", 104); rect(bl, bl + v, B, X); rect(br - v, br, B, X); low_bowl("ы", bl + 40, P("ы.r", 546)); }},
{0x454, [] {
    double v = rv("є"), h = rh("є"), x = P("є.x", 350), y = P("є.y", 298), hb = P("є.h", 91);
    pen({{br - v / 2, P("є.yu", 415), 90, v}, {x, bt - h / 2, 180, h}, {bl + v / 2, (bt + bb) / 2, 270, v}, {x, bb + h / 2, 0, h}, {br - v / 2, P("є.yl", 205), 90, v}}, {Klend("є"), Klow("є"), Klow("є"), Klend("є")});
    rect(bl + 60, P("є.r", 478), y - hb / 2, y + hb / 2);
}},
{0x44D, [] { mirrored(0x454); }},
{0x44E, [] { double v = P("ю.v", 104), h = P("ю.h", 92), y = P("ю.y", 298), l = P("ю.l", 270); rect(bl, bl + v, B, X); rect(bl + 40, l + 50, y - h / 2, y + h / 2); ring(l, br, bb, bt, P("ю.rv", 105), rh("ю"), Klow("ю"), Klow("ю")); }},
{0x44F, [] {
    double v = P("я.v", 104), h = P("я.h", 92), b = P("я.y", 210), x = P("я.x", 230), w = P("я.w", 120), vr = P("я.rv", 105);
    rect(br - v, br, B, X);
    pen({{br - 40, X - h / 2, 180, h}, {x, X - h / 2, 180, h}, {P("я.l", 40) + vr / 2, (b + X) / 2 + P("я.yc", 0, 20), 270, vr}, {x + P("я.dx", 0, 30), b + h / 2, 0, h}, {br - 40, b + h / 2, 0, h}}, {arcs("arc_ya")});
    strip(bl, B, P("я.leg", 120), b + h / 2, w);
}},
{0x452, [] {
    double v = sv("ђ"), h = rh("ђ"), x = br - v / 2;
    dje();
    pen({{x, P("dje_yc", 390), 270, v}, {x, P("ђ.y", 0), 270, v}, {P("ђ.end", 406), bb + h / 2, 180, h, 2}}, {arcs("arc_hook", "ђ")});
}},
{0x45B, [] { double v = sv("ћ"); dje(); rect(br - v, br, B, P("dje_yc", 390)); }},
