// Accents (the spacing ones; mark() sets them over the letters) and accented letters.
{0xB4, [] { double w = P("acute_w0", 115), u = P("acute_w1", 150); poly({{bl, bb}, {bl + w, bb}, {br, bt}, {br - u, bt}}); }},
{0x301, [] { base(0xB4); }},
{'`', [] { double w = P("acute_w0", 115), u = P("acute_w1", 150); poly({{br - w, bb}, {br, bb}, {bl + u, bt}, {bl, bt}}); }},
{0x2C6, [] { hat(bl, br, bb, bt); }},
{0x2DC, [] { wave("tilde", bl, br, bb, bt, P("tilde_h", 62)); }},
{0x306, [] { double t = P("breve_t", 62); K k = arcs("arc_breve", nullptr, .6, .6); pen({{bl + t / 2, bt, 270, t}, {(bl + br) / 2, bb + t / 2, 0, t}, {br - t / 2, bt, 90, t}}, {k}); }},
{0x308, [] { double w = P("diaer_w", 122); rect(bl, bl + w, bb, bt); rect(br - w, br, bb, bt); }},
{0xA8, [] { base(0x308); }},
{0xB8, [] {
    double x = P("ced_x", 167), w = P("ced_s", 85), xb = P("ced_xb", 135), y1 = P("ced_y1", -64), y2 = P("ced_y2", -133), y3 = P("ced_y3", -170), ym = P("ced_ym", -145), l = P("ced_l", 118);
    double xm = P("ced_xm", 250, 15), xr = br - P("ced_v", 65 * heavy, 8), xi = P("ced_xi", 235, 15), ko = P("ced_ko", .6, .08), ki = P("ced_ki", .6, .05);
    Draw({x, bt}).line({x + w, bt}).line({x + w - (x - xb) * (bt - y1) / (bt - y2), y1}).arc(0, {br, ym}, 270, ko, ko).arc(270, {xm, bb}, 180, ko, ko).line({l, bb}).line({l, y3}).line({xi, y3})
        .arc(0, {xr, (y2 + y3) / 2}, 90, ki, ki).arc(90, {xi, y2}, 180, ki, ki).line({xb, y2}).done();
}},
{0xC1, [] { base('A'); mark(0xB4, "Á"); }}, // Á
{0xC9, [] { base('E'); mark(0xB4, "É"); }}, // É
{0xCD, [] { base('I'); mark(0xB4, "Í"); }}, // Í
{0xD3, [] { base('O'); mark(0xB4, "Ó"); }}, // Ó
{0xDA, [] { base('U'); mark(0xB4, "Ú"); }}, // Ú
{0xDD, [] { base('Y'); mark(0xB4, "Ý"); }}, // Ý
{0xE1, [] { base('a'); mark(0xB4, "á"); }}, // á
{0xE9, [] { base('e'); mark(0xB4, "é"); }}, // é
{0xF3, [] { base('o'); mark(0xB4, "ó"); }}, // ó
{0xFA, [] { base('u'); mark(0xB4, "ú"); }}, // ú
{0xFD, [] { base('y'); mark(0xB4, "ý"); }}, // ý
{0xC0, [] { base('A'); mark('`', "À"); }}, // À
{0xC8, [] { base('E'); mark('`', "È"); }}, // È
{0xCC, [] { base('I'); mark('`', "Ì"); }}, // Ì
{0xD2, [] { base('O'); mark('`', "Ò"); }}, // Ò
{0xD9, [] { base('U'); mark('`', "Ù"); }}, // Ù
{0xE0, [] { base('a'); mark('`', "à"); }}, // à
{0xE8, [] { base('e'); mark('`', "è"); }}, // è
{0xF2, [] { base('o'); mark('`', "ò"); }}, // ò
{0xF9, [] { base('u'); mark('`', "ù"); }}, // ù
{0xC2, [] { base('A'); mark(0x2C6, "Â"); }}, // Â
{0xCA, [] { base('E'); mark(0x2C6, "Ê"); }}, // Ê
{0xCE, [] { base('I'); mark(0x2C6, "Î"); }}, // Î
{0xD4, [] { base('O'); mark(0x2C6, "Ô"); }}, // Ô
{0xDB, [] { base('U'); mark(0x2C6, "Û"); }}, // Û
{0xE2, [] { base('a'); mark(0x2C6, "â"); }}, // â
{0xEA, [] { base('e'); mark(0x2C6, "ê"); }}, // ê
{0xF4, [] { base('o'); mark(0x2C6, "ô"); }}, // ô
{0xFB, [] { base('u'); mark(0x2C6, "û"); }}, // û
{0xC3, [] { base('A'); mark(0x2DC, "Ã"); }}, // Ã
{0xD1, [] { base('N'); mark(0x2DC, "Ñ"); }}, // Ñ
{0xD5, [] { base('O'); mark(0x2DC, "Õ"); }}, // Õ
{0xE3, [] { base('a'); mark(0x2DC, "ã"); }}, // ã
{0xF1, [] { base('n'); mark(0x2DC, "ñ"); }}, // ñ
{0xF5, [] { base('o'); mark(0x2DC, "õ"); }}, // õ
{0xC4, [] { base('A'); mark(0x308, "Ä"); }}, // Ä
{0xCB, [] { base('E'); mark(0x308, "Ë"); }}, // Ë
{0xCF, [] { base('I'); mark(0x308, "Ï"); }}, // Ï
{0xD6, [] { base('O'); mark(0x308, "Ö"); }}, // Ö
{0xDC, [] { base('U'); mark(0x308, "Ü"); }}, // Ü
{0x178, [] { base('Y'); mark(0x308, "Ÿ"); }}, // Ÿ
{0xE4, [] { base('a'); mark(0x308, "ä"); }}, // ä
{0xEB, [] { base('e'); mark(0x308, "ë"); }}, // ë
{0xF6, [] { base('o'); mark(0x308, "ö"); }}, // ö
{0xFC, [] { base('u'); mark(0x308, "ü"); }}, // ü
{0xFF, [] { base('y'); mark(0x308, "ÿ"); }}, // ÿ
{0xC5, [] { base('A'); ringmark("Å"); }}, // Å
{0xE5, [] { base('a'); ringmark("å"); }}, // å
{0x160, [] { base('S'); caron("Š"); }}, // Š
{0x161, [] { base('s'); caron("š"); }}, // š
{0xC7, [] { base('C'); cedilla("Ç"); }}, // Ç
{0xE7, [] { base('c'); cedilla("ç"); }}, // ç
{0xED, [] { istem(); mark(0xB4, "í", (box('i').l + box('i').r) / 2); }}, // í
{0xEC, [] { istem(); mark('`', "ì", (box('i').l + box('i').r) / 2); }}, // ì
{0xEE, [] { istem(); mark(0x2C6, "î", (box('i').l + box('i').r) / 2); }}, // î
{0xEF, [] { istem(); mark(0x308, "ï", (box('i').l + box('i').r) / 2); }}, // ï

// Letters of their own.
{0xC6, [] {
    double v = SV("Æ"), h = SH("Æ"), x = P("Æ.x", 485), y = P("Æ.y", 396), w = P("Æ.w", 130), ya = P("Æ.ya", 210);
    rect(x, x + v, B, T); rect(P("Æ.top0", 420), P("Æ.top", 945), T - h, T); rect(x + 40, P("Æ.mid", 895), y - h / 2, y + h / 2); rect(x + 40, br, B, B + h);
    double xt = P("Æ.xt", 425), m = (xt - bl) / (T - B);
    strip(bl, B, xt, T, w); rect(bl + w / 2 + m * (ya - B), x + 40, ya - h / 2, ya + h / 2);
}},
{0xE6, [] {
    double v = P("æ.v", 108), h = rh("æ"), x = P("æ.x", 450), xc = P("æ.xc", 700), y0 = P("æ.y0", 260), r = P("æ.xr", 545);
    double l = r - 2 * v / 2;
    // e
    pen({{br - v / 2, y0, 90, v}, {br - v / 2, P("æ.y1", 300, 25), 90, v}, {xc, bt - h / 2, 180, h}, {l + v / 2, (bt + bb) / 2, 270, v}, {xc, bb + h / 2, 0, h}, {P("æ.r", 944) - v / 2, P("æ.yl", 195), 90, v}}, {Klend("æ"), arcs("arc_low_end2"), Klow("æ"), Klow("æ"), Klend("æ")});
    rect(l + 53, br - 7, y0, y0 + P("æ.bar", 88));
    // a
    pen({{P("æ.lt", 65) + v / 2, P("æ.yt", 402), 90, v}, {P("æ.xa", 310), bt - h / 2, 0, h}, {l + v / 2, P("æ.ys", 420), 270, v}, {l + v / 2, 300, 270, v}}, {Klend("æ"), arcs("arc_a")});
    pen({{x, P("æ.yj", 330), 180 + P("æ.aj", 5), P("æ.h", 90)}, {bl + v / 2, P("æ.yb", 170), 270, v}, {P("æ.xb", 260), bb + h / 2, 0, h}, {l + v - 20, P("æ.ye", 140), P("æ.ae", 45, 8), P("æ.te", 80 * heavy, 12), 2}}, {arcs("arc_ab"), arcs("arc_ab"), arcs("arc_abj", nullptr, .6, .6)});
}},
{0x152, [] {
    double v = SV("Œ"), h = SH("Œ"), rvv = RV("Œ"), r = RH("Œ"), x = P("Œ.x", 505), y = P("Œ.y", 396), xo = P("Œ.xo", 320);
    rect(x, x + v, B, T); rect(x + 40, P("Œ.top", 945), T - h, T); rect(x + 40, P("Œ.mid", 895), y - h / 2, y + h / 2); rect(x + 40, br, B, B + h);
    pen({{x + v / 2, P("Œ.yt", 600), 90, rvv}, {xo, bt - r / 2, 180, r}, {bl + rvv / 2, (bt + bb) / 2, 270, rvv}, {xo, bb + r / 2, 0, r}, {x + v / 2, P("Œ.yb", 160), 90, rvv}}, {arcs("arc_oe"), Kcap("Œ"), Kcap("Œ"), arcs("arc_oe")});
}},
{0x153, [] {
    double v = P("œ.v", 108), h = rh("œ"), xc = P("œ.xc", 700), y0 = P("œ.y0", 260), l = P("œ.x", 440);
    pen({{br - v / 2, y0, 90, v}, {br - v / 2, P("œ.y1", 300, 25), 90, v}, {xc, bt - h / 2, 180, h}, {l + v / 2, (bt + bb) / 2, 270, v}, {xc, bb + h / 2, 0, h}, {P("œ.r", 944) - v / 2, P("œ.yl", 195), 90, v}}, {Klend("œ"), arcs("arc_low_end2"), Klow("œ"), Klow("œ"), Klend("œ")});
    rect(l + 53, br - 7, y0, y0 + P("œ.bar", 88));
    ring(bl, P("œ.xr", 548), bb, bt, v, h, Klow("œ"), Klow("œ"));
}},
{0xDF, [] {
    double v = sv("ß"), h = rh("ß"), hr = rh("ß"), y = P("ß.y", 413), vr = rv("ß"), xb = P("ß.xb", 400), xe = P("ß.end", 240), up = P("ß.up", 25);
    pen({{bl + v / 2, B, 90, v}, {bl + v / 2, P("ß.y1", 580), 90, v}, {P("ß.xt", 330), bt - h / 2, 0, h}, {P("ß.r", 598) - vr / 2, P("ß.yu", 620), 270, vr}, {P("ß.xm", 440, 20), y, 180, P("ß.m", 95)}, {P("ß.xl", 275), y, 180, P("ß.m", 95)}}, {arcs("arc_low", "ß"), arcs("arc_low", "ß"), arcs("arc_ze")});
    pen({{P("ß.xl", 275), y, 0, P("ß.m", 95)}, {P("ß.xm2", 420, 20), y, 0, P("ß.m", 95)}, {br - vr / 2, P("ß.yl", 230), 270, vr}, {xb, bb + hr / 2, 180, hr}, {xe, bb + hr / 2 + up, 180 - even(xb - xe, up), hr}}, {arcs("arc_ze"), arcs("arc_low", "ß"), arcs("arc_low", "ß"), arcs("arc_sz", nullptr, .5, .5)});
}},
{0xD0, [] { K k = arcs("arc_D"); double x = P("Ð.x", 480), y = P("Ð.y", 398), h = P("Ð.h", 95), l = P("Ð.l", 83); rect(l, l + SV("D"), B, T); bowlcap("D", l + 40, br, B, T, x, x, (bt + bb) / 2, k, k); rect(bl, P("Ð.r", 515), y - h / 2, y + h / 2); }},
{0xDE, [] { K k = arcs("arc_P", "Þ"); double b = P("Þ.y", 135), x = P("Þ.x", 560), t = P("Þ.t", 635); rect(bl, bl + SV("Þ"), bb, bt); bowlcap("Þ", bl + 40, br, b, t, x, x, (b + t) / 2, k, k); }},
{0xF0, [] {
    double v = rv("ð"), h = rh("ð"), t = P("ð.t", 575);
    double r = P("ð.r", 653);
    ring(bl, r, bb, t, v, h, Klow("ð"), Klow("ð"));
    double x = r - v / 2, w = P("ð.w", 90);
    pen({{x, (bb + t) / 2, 90, v}, {x, P("ð.y", 480), 90, v}, {P("ð.xt", 320), bt - P("ð.h", 80) / 2, 180, P("ð.h", 80)}, {P("ð.x", 60) + w / 2, P("ð.yt", 685), 270, w}}, {arcs("arc_eth", nullptr, .6, .6), arcs("arc_eth", nullptr, .6, .6), arcs("arc_ethl", nullptr, .65, .65)});
    bar({P("ð.x0", 105), P("ð.b0", 590)}, {P("ð.x1", 660), P("ð.b1", 775)}, P("ð.bw", 62));
}},
{0xFE, [] { double v = sv("þ"); rect(bl, bl + v, D, bt); bowl("þ", bl + v, br, P("p.b", -26), XO, false); }},
{0xD8, [] { ring(bl, br, OB, OT, RV("Ø"), RH("Ø"), Kcap("Ø"), Kcap("Ø")); double w = P("Ø.w", 105); strip(P("Ø.x", 80), bb, P("Ø.xt", 720), bt, w); }},
{0xF8, [] { ring(bl, br, OB, XO, rv("ø"), rh("ø"), Klow("ø"), Klow("ø")); double w = P("ø.w", 85); strip(P("ø.x", 85), bb, P("ø.xt", 545), bt, w); }},
{0x192, [] {
    double v = P("ƒ.v", 105), h = P("ƒ.h", 98), y = P("ƒ.y", 479), a = P("ƒ.a", 80, 4);
    pen({{bl, bb + P("ƒ.eb", 52), P("ƒ.e", 0, 10), h, 2}, {P("ƒ.x", 255), P("ƒ.y0", 90), a, v}, {P("ƒ.x", 255) + (P("ƒ.y1", 600) - P("ƒ.y0", 90)) / std::tan(a * M_PI / 180), P("ƒ.y1", 600), a, v}, {br, bt - P("ƒ.et", 60), P("ƒ.e2", 0, 10), h, 2}}, {arcs("arc_fl")});
    rect(P("ƒ.l", 110), P("ƒ.r", 500), y - P("ƒ.b", 100) / 2, y + P("ƒ.b", 100) / 2);
}},

// Punctuation.
{0xA1, [] { turned('!'); }}, {0xBF, [] { turned('?'); }},
{'"', [] { double w = P("dq_w", 118), b = P("dq_b", 88); for (double x : {bl, br - w}) poly({{x + (w - b) / 2, bb}, {x + (w + b) / 2, bb}, {x + w, bt}, {x, bt}}); }},
{0x2013, [] { rect(bl, br, bb, bt); }}, {0x2014, [] { rect(bl, br, bb, bt); }}, {0xAD, [] { rect(bl, br, bb, bt); }}, {0xAF, [] { rect(bl, br, bb, bt); }}, {'_', [] { rect(bl, br, bb, bt); }},
{0xB7, [] { rect(bl, br, bb, bt); }}, {0x2219, [] { rect(bl, br, bb, bt); }}, {'|', [] { rect(bl, br, bb, bt); }},
{0xA6, [] { double g = P("bbar_gap", 170), y = P("bbar_y", 400); rect(bl, br, bb, y - g / 2); rect(bl, br, y + g / 2, bt); }},
{0x2026, [] { double w = P("ell_w", 150), c = (bl + br) / 2; rect(bl, bl + w, bb, bt); rect(c - w / 2, c + w / 2, bb, bt); rect(br - w, br, bb, bt); }},
{0x2022, [] { double x = (bl + br) / 2, y = (bb + bt) / 2, r = (br - bl) / 2; dot(x, y, 2 * r); }},
{0x2019, [] { Box c = box(','); moved(',', bl - c.l, bt - c.t); }}, {0x201A, [] { Box c = box(','); moved(',', bl - c.l, bt - c.t); }},
{0x2018, [] { turned(0x2019); }}, {0x201D, [] { double w = P("dcomma_w", 134); narrow_comma(bl, bl + w, bt); narrow_comma(br - w, br, bt); }}, {0x201E, [] { double w = P("dcomma_w", 134); narrow_comma(bl, bl + w, bt); narrow_comma(br - w, br, bt); }}, {0x201C, [] { turned(0x201D); }},
{0x2039, [] { angle(bl, br, bb, bt, P("guil_e", 95), P("guil_f", 60), P("guil_w", 125)); }},
{0x203A, [] { angle(br, bl, bb, bt, P("guil_e", 95), P("guil_f", 60), P("guil_w", 125)); }},
{0xAB, [] { double w = P("guil_dw", 262); for (double x : {bl, br - w}) angle(x, x + w, bb, bt, P("guil_e2", 95), P("guil_f2", 60), P("guil_w2", 110)); }},
{0xBB, [] { double w = P("guil_dw", 262); for (double x : {bl, br - w}) angle(x + w, x, bb, bt, P("guil_e2", 95), P("guil_f2", 60), P("guil_w2", 110)); }},
{'[', [] { double v = P("brk_v", 100), h = P("brk_h", 88); rect(bl, bl + v, bb, bt); rect(bl, br, bt - h, bt); rect(bl, br, bb, bb + h); }},
{']', [] { double v = P("brk_v", 100), h = P("brk_h", 88); rect(br - v, br, bb, bt); rect(bl, br, bt - h, bt); rect(bl, br, bb, bb + h); }},
{'{', [] {
    double v = P("brc_v", 100), h = P("brc_h", 75), x = P("brc_x", 95) + v / 2, c = (bt + bb) / 2, hm = P("brc_m", 60);
    K k = arcs("arc_brc", nullptr, .6, .6), q = arcs("arc_brq", nullptr, .6, .6);
    pen({{br, bt - h / 2, 180, h, 2}, {x, P("brc_y1", 640), 270, v}, {x, P("brc_y2", 440), 270, v}, {bl, c, 180, hm}}, {k, k, q});
    pen({{bl, c, 0, hm}, {x, bt + bb - P("brc_y2", 440), 270, v}, {x, bt + bb - P("brc_y1", 640), 270, v}, {br, bb + h / 2, 0, h, 2}}, {q, q, k});
}},
{'}', [] { mirrored('{'); }},
{'\\', [] { double w = P("slash_w", 125); strip(br - w, B, bl, T, w); }},
{'^', [] { chevron(bl, br, bb, bt, P("caret_w", 95), P("caret_a", 105), P("caret_in", 110), 0); }},
{'~', [] { wave("swung", bl, br, bb, bt, P("swung_h", 78)); }},
{'*', [] {
    double t = P("ast_t", 80), t2 = P("ast_t2", 80), x = (bl + br) / 2, y = (bb + bt) / 2, a = P("ast_a", 31, 5) * M_PI / 180, r = (br - bl) / 2 - t2 / 2 * std::sin(a);
    rect(x - t / 2, x + t / 2, bb, bt);
    Pt d{r, r * std::tan(a)};
    bar({x - d.x, y - d.y}, {x + d.x, y + d.y}, t2); bar({x - d.x, y + d.y}, {x + d.x, y - d.y}, t2);
}},
{0x2020, [] { double x = (bl + br) / 2, v = P("dag_v", 97), y = P("dag_y1", 548), h = P("dag_h", 95); rect(x - v / 2, x + v / 2, bb, bt); rect(bl, br, y - h / 2, y + h / 2); }},
{0x2021, [] { double x = (bl + br) / 2, v = P("dag_v", 97), y = P("dag_y", 565), h = P("dag_h", 95), y2 = P("dag_y2", 165); rect(x - v / 2, x + v / 2, bb, bt); rect(bl, br, y - h / 2, y + h / 2); rect(bl, br, y2 - h / 2, y2 + h / 2); }},
{0xA7, [] {
    // an S whose belly closes, and the same turned round below; the halves differ a little
    auto half = [](const string& s) {
        double v = P("§.v", 100), h = P("§.h", 85);
        pen({{P(s + ".r", 575) - v / 2, P(s + ".yu", 640), 90, v}, {(bl + br) / 2 + P(s + ".xt", 0, 25), bt - h / 2, 180, h}, {P(s + ".l", 65) + v / 2, P(s + ".y1", 660), 270, v}, {P(s + ".xm", 330, 20), P(s + ".ym", 520), 360 - P(s + ".a", 25, 8), P(s + ".s", 100)}, {br - v / 2, P(s + ".y2", 385), 270, v}, {P(s + ".xe", 430, 10), P(s + ".ye", 205, 10), 180 + P(s + ".ae", 30, 5), P(s + ".te", 40 * heavy, 5)}}, {arcs("arc_sec", nullptr, .7, .7), arcs("arc_sec", nullptr, .7, .7), arcs("arc_secm", nullptr, .6, .6)});
    };
    half("§");
    size_t n = t_g->c.size();
    half("§low");
    each(n, [&](Pt& p) { p.x = bl + br - p.x, p.y = bt + bb - p.y; }, false);
}},
{0xB6, [] {
    double v = P("¶.v", 80), l = P("¶.x", 285), k = P("¶.k", .7, .1), y = P("¶.y", 445), g = P("¶.top", 60);
    rect(br - v, br, bb, bt); rect(l, l + v, bb, bt); rect(l, br, bt - g, bt);
    double ym = (bt + y) / 2, xm = P("¶.xm", 220);
    Draw({l + 20, bt}).line({xm, bt}).arc(180, {bl, ym}, 270, k, k).arc(270, {xm, y}, 0, k, k).line({l + 20, y}).done();
}},

// Money, mathematics, signs.
{'#', [] {
    double w = P("#.w", 95), h = P("#.h", 88), y = P("#.y", 560), y2 = P("#.y2", 235), a = P("#.a", 45), dx = P("#.dx", 120), x1 = P("#.x1", 90), x2 = P("#.x2", 345);
    rect(bl + a, br, y - h / 2, y + h / 2); rect(bl, br - a, y2 - h / 2, y2 + h / 2);
    strip(x1, B, x1 + dx, T, w); strip(x2, B, x2 + dx, T, w);
}},
{'$', [] {
    double v = RV("$"), h = RH("$"), s = P("$.spine", 108), x = P("$.xt", 390), x2 = P("$.xb", 395), t = P("$.t", 790), b = P("$.b", -35), c = (bl + br) / 2 + P("$.dx", 0, 5), w = P("$.w", 100);
    pen({{P("$.r", 710) - v / 2, P("$.yu", 575), 90, v}, {x, t - h / 2, 180, h}, {P("$.l", 48) + v / 2, P("$.y1", 590), 270, v}, {P("$.xm", 395, 25), P("$.ym", 400), 360 - P("$.ang", 8), s}, {br - v / 2, P("$.y2", 200), 270, v}, {x2, b + h / 2, 180, h}, {bl + v / 2, P("$.yl", 235), 90, v}},
        {Kend("$"), arcs("arc_S", "$"), arcs("arc_spine", "$", .6, .6), arcs("arc_spine", "$", .6, .6), arcs("arc_S", "$"), Kend("$")});
    rect(c - w / 2, c + w / 2, bb, bt);
}},
{0xA2, [] {
    double v = P("¢.v", 110), h = P("¢.h", 98), x = P("¢.xm", 350), b = P("¢.b", 60), t = P("¢.t", 692);
    pen({{P("¢.r", 632) - v / 2, P("¢.yu", 505), 90, v}, {x, t - h / 2, 180, h}, {bl + v / 2, (t + b) / 2, 270, v}, {x, b + h / 2, 0, h}, {br - v / 2, P("¢.yl", 305), 90, v}}, {Klend("¢"), Klow("¢"), Klow("¢"), Klend("¢")});
    double w = P("¢.w", 78); strip(P("¢.x", 165), bb, P("¢.xt", 450), bt, w); }},
{0xA3, [] {
    double v = P("£.v", 115), h = P("£.h", 100), y = P("£.y", 415), hb = P("£.hb", 85), l = P("£.l", 108) + v / 2, l2 = P("£.lx", 165) + v / 2, y1 = P("£.y1", 590), y2 = P("£.y2", 270);
    double b = P("£.b0", 45), hf = P("£.h2", 95), x1 = P("£.bx", 300, 20), x2 = x1 + P("£.len", 260, 10), b2 = bb + h / 2, ex = l2 - P("£.back", 50, 2);
    pen({{P("£.r", 735) - v / 2, P("£.yu", 525), 90, v}, {P("£.x", 440), bt - h / 2, 180, h}, {l, y1, 270, v}, {(l + l2) / 2, (y1 + y2) / 2, 270 + even(y1 - y2, l2 - l), v}, {l2, y2, 270, v}, {ex, b, 270 - even(y2 - b, l2 - ex), P("£.et", 90 * heavy, 10), 1}}, {Kend("£"), Kcap("£"), arcs("arc_pd", nullptr, .5, .5)});
    pen({{P("£.b1", 62), b, 0, hf, 2}, {x1, b, 0, hf}, {(x1 + x2) / 2, (b + b2) / 2, even(x2 - x1, b2 - b), (h + hf) / 2}, {x2, b2, 0, h}, {br - v / 2, P("£.yl", 230), 90, v}}, {arcs("arc_pd", nullptr, .5, .5), arcs("arc_pd", nullptr, .5, .5), arcs("arc_pd", nullptr, .5, .5), Kend("£")});
    rect(bl, P("£.br", 530), y - hb / 2, y + hb / 2);
}},
{0xA4, [] {
    double t = P("¤.t", 72), l = P("¤.l", 65), y = P("¤.y", 285), h = P("¤.r", 215), c = (bl + br) / 2, w = (br - bl) / 2, u = (bt + bb) / 2, k = (bt - bb) / 2, i = P("¤.i", 130);
    ring(l, bl + br - l, y - h, y + h, P("¤.v", 90), P("¤.h", 82), arcs("arc_cur"), arcs("arc_cur"));
    for (double sx : {-1., 1.}) for (double sy : {-1., 1.}) bar({c + sx * (w - t * .354), u + sy * (k - t * .354)}, {c + sx * i, u + sy * i}, t);
}},
{0xA5, [] {
    double y = P("¥.y", 440), c = (bl + br) / 2 + P("¥.dx", 0, 2), v = P("¥.v", 116), w = P("¥.w", 135), h = P("¥.h", 80), y1 = P("¥.y1", 405), y2 = P("¥.y2", 240), a = P("¥.a", 30);
    poly({{bl, T}, {bl + w, T}, {c, y + P("¥.in", 80)}, {br - w, T}, {br, T}, {c + v / 2, y}, {c + v / 2, B}, {c - v / 2, B}, {c - v / 2, y}});
    rect(bl + a, br - a, y1 - h / 2, y1 + h / 2); rect(bl + a, br - a, y2 - h / 2, y2 + h / 2);
}},
{0x20AC, [] {
    double v = RV("€"), h = RH("€"), x = P("€.x", 480), l = P("€.l", 85), hb = P("€.h", 82), y1 = P("€.y1", 490), y2 = P("€.y2", 320), s = P("€.s", 30);
    pen({{br - v / 2, P("€.yu", 535), 90, v}, {x, OT - h / 2, 180, h}, {l + v / 2, (OT + OB) / 2, 270, v}, {x, OB + h / 2, 0, h}, {br - v / 2, P("€.yl", 285), 90, v}}, {Kend("€"), Kcap("€"), Kcap("€"), Kend("€")});
    double r1 = P("€.r1", 600), r2 = P("€.r2", 560);
    poly({{bl, y1 - hb / 2}, {r1 - s, y1 - hb / 2}, {r1, y1 + hb / 2}, {bl + s, y1 + hb / 2}});
    poly({{bl, y2 - hb / 2}, {r2 - s, y2 - hb / 2}, {r2, y2 + hb / 2}, {bl + s, y2 + hb / 2}});
}},
{0x2116, [] {
    double v = SV("№"), r = P("№.r", 760), s = P("№.s", 112), a = P("№.a", 105), w = P("№.w", 140), u = P("№.u", 92), l = P("№.l", 838);
    rect(bl, bl + v, B, T); rect(r - s, r, B, T); strip(r - a - w, B, bl + a, T, w);
    ring(l, br, P("№.b", 225), P("№.t", 625), u, P("№.h", 78), arcs("arc_num"), arcs("arc_num"));
    rect(P("№.x", 832), P("№.x2", 1277), B, P("№.y", 98));
}},
{0x2122, [] {
    double v = P("™.v", 65), h = P("™.h", 60), r = P("™.r", 360), l = P("™.l", 400), c = (l + br) / 2, x = P("™.c", 190), xt = P("™.xt", 90), a = P("™.a", 60) / 2;
    rect(bl, r, bt - h, bt); rect(x - v / 2, x + v / 2, bb, bt);
    double w = P("™.w", 62);
    poly({{l, bb}, {l, bt}, {l + xt, bt}, {c, bb + P("™.in", 110)}, {br - xt, bt}, {br, bt}, {br, bb}, {br - w, bb}, {br - w, bt - P("™.ys", 120)}, {c + a, bb}, {c - a, bb}, {l + w, bt - P("™.ys", 120)}, {l + w, bb}});
}},
{0xA9, [] {
    double t = P("copy_t", 45), v = P("©.v", 90), h = P("©.h", 82), r = P("©.r", 640), l = P("©.l", 215), b = P("©.b", 135), u = P("©.t", 640), x = P("©.x", 430);
    ring(bl, br, bb, bt, t, t, arcs("arc_copy", nullptr, .56, .56), arcs("arc_copy", nullptr, .56, .56));
    K k = arcs("arc_copyc", nullptr, .7, .7);
    pen({{r - v / 2, P("©.yu", 485), 90, v}, {x, u - h / 2, 180, h}, {l + v / 2, (b + u) / 2, 270, v}, {x, b + h / 2, 0, h}, {r - v / 2, P("©.yl", 280), 90, v}}, {k});
}},
{0xAE, [] {
    double t = P("copy_t", 45), l = P("®.l", 235), v = P("®.v", 72), h = P("®.h", 62), b = P("®.b", 165), u = P("®.t", 625), y = P("®.y", 335), r = P("®.r", 625), x = P("®.x", 500);
    ring(bl, br, bb, bt, t, t, arcs("arc_copy", nullptr, .56, .56), arcs("arc_copy", nullptr, .56, .56));
    K k = arcs("arc_reg", nullptr, .7, .7);
    rect(l, l + v, b, u); cap2(h, v, l + 20, r, y, u, x, x, (y + u) / 2, k, k);
    strip(P("®.lx", 575), b, P("®.lt", 480), y + 20, P("®.w", 85));
}},
{0xAA, [] {
    double v = P("ª.v", 62), h = P("ª.h", 55), r = P("ª.r", 300), l = P("ª.l", 40), H = bt - bb, x = P("ª.xb", 140);
    K k = arcs("arc_ord", nullptr, .7, .7);
    pen({{l + v / 2, bb + H * .68, 90, v}, {P("ª.x", 175), bt - h / 2, 0, h}, {r - v / 2, bb + H * P("ª.y", .7), 270, v}, {r - v / 2, bb, 270, v}}, {k});
    poly({{r - 20, bb}, {br, bb}, {br - 8, bb + 40}, {r, bb + 70}, {r - 20, bb + 70}});
    pen({{r - 30, bb + H * P("ª.m", .57), 185, P("ª.mh", 52)}, {bl + v / 2, bb + H * P("ª.yb", .28), 270, v}, {x, bb + h / 2, 0, h}, {r - v / 2, bb + h / 2 + P("ª.up", 25, 8), even(r - v / 2 - x, P("ª.up", 25, 8)), h, 2}}, {k, k, arcs("arc_abj2", nullptr, .5, .5)});
}},
{0xBA, [] { double v = P("º.v", 70), h = P("º.h", 60); K k = arcs("arc_ordo"); ring(bl, br, bb, bt, v, h, k, k); }},
{0xB0, [] { double v = P("°.v", 70), h = P("°.h", 65); K k = arcs("arc_deg", nullptr, .6, .6); ring(bl, br, bb, bt, v, h, k, k); }},
{0xB9, [] { sup1(bl, br, bb, bt, sup_v()); }}, {0xB2, [] { sup2(bl, br, bb, bt); }}, {0xB3, [] { sup3(bl, br, bb, bt); }},
{0xBC, [] { double h = P("frac_h", 434), s = P("frac_s", 75); sup1(P("¼.l1", 70), P("¼.r1", 267), T - h, T, P("frac_v", 96)); sup4(P("¼.x", 445), br, B, B + h, P("¼.r4", 45)); strip(P("¼.b", 80), B, P("¼.t", 610), T, s); }},
{0xBD, [] { double h = P("frac_h", 434), s = P("frac_s", 75); sup1(P("½.l1", 70), P("½.r1", 267), T - h, T, P("frac_v", 96)); sup2(P("½.x", 450), br, B, B + h + 10); strip(P("½.b", 80), B, P("½.t", 610), T, s); }},
{0xBE, [] { double h = P("frac_h", 434), s = P("frac_s", 75); sup3(bl, bl + P("frac_w3", 392), T - h - 6, bt); sup4(P("¾.x", 470), br, B, B + h, P("¾.r4", 45)); strip(P("¾.b", 130), B, P("¾.t", 670), T, s); }},
{0xAC, [] { double h = P("not_h", 92), v = P("not_v", 92); rect(bl, br, bt - h, bt); rect(br - v, br, bb, bt); }},
{0xB1, [] { double x = (bl + br) / 2 + P("±.dx", 0, 3), y = P("±.y", 360), v = P("±.v", 92), h = P("±.h", 90), g = P("±.g", 160); rect(bl, br, y - h / 2, y + h / 2); rect(x - v / 2, x + v / 2, g, bt); rect(bl, br, bb, bb + h); }},
{0xB5, [] {
    double v = sv("µ"), h = rh("µ"), x = br - v;
    rect(x, br, B, X); rect(bl, bl + v, bb, X);
    pen({{bl + v / 2, X, 270, v}, {bl + v / 2, P("u.y", 125, 30), 270, v}, {(bl + x) / 2 + P("µ.bot", 0, 15), P("µ.b", -26) + h / 2, 0, h}, {x + 35, P("u.join", 110, 25), P("arch_ang", 45, 8), P("arch_thin", 75 * heavy, 12), 2}}, {arcs("arc_arch_r", "µ"), arcs("arc_arch_r", "µ"), arcs("arc_arch_l", "µ", .6, .6)});
}},
{0xD7, [] { double t = P("×.t", 97), c = (bl + br) / 2, y = (bt + bb) / 2, r = (br - bl) / 2 - t * .354; bar({c - r, y - r}, {c + r, y + r}, t); bar({c - r, y + r}, {c + r, y - r}, t); }},
{0xF7, [] { double x = (bl + br) / 2, y = (bt + bb) / 2, h = P("÷.h", 90), d = P("÷.d", 148); rect(bl, br, y - h / 2, y + h / 2); dot(x, bt - d / 2, d); dot(x, bb + d / 2, d); }},
{'<', [] { angle(bl, br, bb, bt, P("lt_e", 100), P("lt_f", 100), P("lt_w", 170)); }},
{'>', [] { angle(br, bl, bb, bt, P("lt_e", 100), P("lt_f", 100), P("lt_w", 170)); }},
{0x2264, [] { double h = P("le_h", 90), b = P("le_b", 205); angle(bl, br, b, bt, P("le_e", 98), P("le_f", 95), P("le_w", 190), P("le_up", 0)); rect(bl, br, bb, bb + h); }},
{0x2265, [] { double h = P("le_h", 90), b = P("le_b", 205); angle(br, bl, b, bt, P("le_e", 98), P("le_f", 95), P("le_w", 190), P("le_up", 0)); rect(bl, br, bb, bb + h); }},
{'=', [] { double h = P("eq_h", 97); rect(bl, br, bb, bb + h); rect(bl, br, bt - h, bt); }},
{0x2260, [] { double h = P("ne_h", 90), y = P("ne_y1", 520), y2 = P("ne_y2", 300), w = P("ne_w", 90); rect(bl, br, y - h / 2, y + h / 2); rect(bl, br, y2 - h / 2, y2 + h / 2); double x = P("ne_x", 260), xt = P("ne_xt", 540), e = w / 2 * (xt - x) / std::hypot(xt - x, bt - bb); bar({x, bb + e}, {xt, bt - e}, w); }},
{0x2248, [] { double h = P("ae_g", 178); wave("approx", bl, br, bt - h, bt, P("approx_h", 80)); wave("approx", bl, br, bb, bb + h, P("approx_h", 80)); }},
{0x2206, [] { double h = P("∆.h", 82), f = P("∆.f", 150), w = P("∆.w", 135), yl = P("∆.y", 60), c = (bl + br) / 2; poly({{bl, B}, {bl, yl}, {c - f / 2, T}, {c + f / 2, T}, {br, yl}, {br, B}}); hole({{bl + w, B + h}, {c, T - P("∆.in", 130)}, {br - w, B + h}}); }},
{0x221A, [] {
    double w = P("√.w", 70), x = P("√.x", 215), xt = br;
    poly({{x, bb}, {x + P("√.f", 95), bb}, {xt, bt}, {xt - w, bt}, {x + P("√.jx", 55), P("√.jy", 130)}, {P("√.x2", 160), P("√.y2", 470)}, {bl, P("√.y1", 420)}, {bl, P("√.ya", 315)}, {P("√.xb", 144), P("√.yb", 372)}});
}},
{0x221E, [] {
    double v = P("∞.v", 88), h = P("∞.h", 85), l = bl + v / 2, r = br - v / 2, c = (bl + br) / 2, y = (bt + bb) / 2, x1 = P("∞.x1", 240), a = P("∞.a", 50, 8), m = P("∞.m", 95);
    K k = arcs("arc_inf", nullptr, .6, .6), q = arcs("arc_infm", nullptr, .55, .55);
    double x2 = bl + br - x1;
    pen({{c, y, a, m}, {x2, bt - h / 2, 0, h}, {r, y, 270, v}, {x2, bb + h / 2, 180, h}, {c, y, 180 - a, m}}, {q, k, k, q});
    pen({{c, y, 180 + a, m}, {x1, bb + h / 2, 180, h}, {l, y, 90, v}, {x1, bt - h / 2, 0, h}, {c, y, 360 - a, m}}, {q, k, k, q});
}},
{0x2030, [] {
    double v = P("‰.v", 72), h = P("‰.h", 68), w = P("‰.w", 252), t = P("‰.t", 440), s = P("‰.s", 78), w2 = P("‰.w2", 250);
    K k = arcs("arc_mille", nullptr, .7, .7);
    ring(bl, bl + w, bt - t, bt, v, h, k, k); double m = P("‰.m", 520);
    ring(m - w2 / 2, m + w2 / 2, bb, bb + t, v, h, k, k); ring(br - w2, br, bb, bb + t, v, h, k, k);
    strip(P("‰.xb", 95), B, P("‰.xt", 530), T, s);
}},
{'@', [] {
    // a slanted a whose stem runs on into the ring
    double v = P("@.v", 72), h = P("@.h", 66), u = P("@.u", 100), g = P("@.g", 75), c = P("@.xc", 460), m = P("@.m", .22, .03), a = std::atan2(1, m) * 180 / M_PI;
    double x = P("@.sx", 553), y0 = P("@.y0", 300), y1 = P("@.y1", 611);
    K k = arcs("arc_at", nullptr, .58, .58), q = arcs("arc_ati", nullptr, .7, .7);
    pen({{P("@.ex", 775), P("@.ey", 90), P("@.ea", 210, 8), P("@.et", 70), 0}, {c, bb + h / 2, 180, h}, {bl + v / 2, (bt + bb) / 2, 90, v}, {c, bt - h / 2, 0, h}, {br - v / 2, P("@.yr", 440), 270, v}, {P("@.xb", 650), P("@.yb", 203), 180, P("@.lh", 72)}, {x, y0, a, u}, {x + m * (y1 - y0), y1, a, u, 1}}, {k, k, k, k, arcs("arc_atr", nullptr, .6, .6), arcs("arc_atj", nullptr, .5, .5)});
    size_t at = t_g->c.size();
    double b = P("@.ib", 150), t = P("@.it", 625);
    ring(P("@.il", 219), P("@.ir", 617), b, t, u, g, q, q);
    each(at, [&](Pt& p) { p.x += m * (p.y - (b + t) / 2); }, false);
}},
{0x338, [] { double w = P("sol_w", 95); strip(bl, bb, br - w, bt, w); }},
