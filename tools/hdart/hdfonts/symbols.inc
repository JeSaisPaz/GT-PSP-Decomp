// Symbols of the Japanese font that the European texts use.
{0x2011, [] { rect(bl, br, bb, bt); }}, {0x2015, [] { rect(bl, br, bb, bt); }}, {0x30FC, [] { rect(bl, br, bb, bt); }}, {0x25A0, [] { rect(bl, br, bb, bt); }},
{0x25CF, [] { dot((bl + br) / 2, (bb + bt) / 2, br - bl); }}, {0x30FB, [] { dot((bl + br) / 2, (bb + bt) / 2, br - bl); }}, {0xFF65, [] { dot((bl + br) / 2, (bb + bt) / 2, br - bl); }},
{0x25CB, [] { double t = P("○.t", 62); K k = arcs("arc_round", nullptr, .552, .552); ring(bl, br, bb, bt, t, t, k, k); }},
{0x25A1, [] { double t = P("□.t", 60); rect(bl, br, bb, bt); hole({{bl + t, bb + t}, {br - t, bb + t}, {br - t, bt - t}, {bl + t, bt - t}}); }},
{0x25B2, [] { poly({{bl, bb}, {br, bb}, {(bl + br) / 2, bt}}); }}, {0x25BC, [] { poly({{bl, bt}, {br, bt}, {(bl + br) / 2, bb}}); }},
{0x25B3, [] {
    double t = P("△.t", 60), c = (bl + br) / 2, h = bt - bb, s = std::hypot(c - bl, h), x = t * (s + c - bl) / h;
    poly({{bl, bb}, {br, bb}, {c, bt}});
    hole({{bl + x, bb + t}, {br - x, bb + t}, {c, bt - t * s / (c - bl)}});
}},
{0x2605, [] { star(1, false); }}, {0x2606, [] { star(1, false); star(1 - P("☆.t", 55) / 161, true); }},
{0x2192, [] {
    double c = (bt + bb) / 2, h = P("→.h", 89) / 2, x = P("→.x", 605), xb = P("→.xb", 648), w = P("→.w", 50);
    poly({{bl, c - h}, {bl, c + h}, {x, c + h}, {xb, bt}, {xb + w, bt}, {br, c}, {xb + w, bb}, {xb, bb}, {x, c - h}});
}},
{0x2190, [] { mirrored(0x2192); }}, {0x2191, [] { quarter(0x2192, 1); }}, {0x2193, [] { quarter(0x2192, -1); }},
{0x2161, [] { double v = P("Ⅱ.v", 122); rect(bl, bl + v, bb, bt); rect(br - v, br, bb, bt); }},
{0x2162, [] { double v = P("Ⅱ.v", 122), c = (bl + br) / 2; rect(bl, bl + v, bb, bt); rect(c - v / 2, c + v / 2, bb, bt); rect(br - v, br, bb, bt); }},
{0x2163, [] { rect(bl, bl + P("Ⅱ.v", 122), bb, bt); chevron(P("Ⅳ.x", 300), br, bt, bb, P("Ⅳ.w", 125), P("Ⅳ.a", 125), P("Ⅳ.in", 130), 0); }},
{0x2164, [] { chevron(bl, br, bt, bb, P("Ⅴ.w", 125), P("Ⅴ.a", 125), P("Ⅴ.in", 130), 0); }},
{0x24B8, [] {
    circle();
    double v = P("Ⓒ.v", 110), h = P("Ⓒ.h", 98), r = P("Ⓒ.r", 725), l = P("Ⓒ.l", 235), b = P("Ⓒ.b", 125), t = P("Ⓒ.t", 700), x = P("Ⓒ.x", 480);
    K k = arcs("arc_circled", nullptr, .75, .75);
    pen({{r - v / 2, P("Ⓒ.yu", 500), 90, v}, {x, t - h / 2, 180, h}, {l + v / 2, (b + t) / 2, 270, v}, {x, b + h / 2, 0, h}, {r - v / 2, P("Ⓒ.yl", 320), 90, v}}, {k});
}},
{0x24C5, [] { circle(); circled_p("Ⓟ", 318); }},
{0x24C7, [] {
    circle(); circled_p("Ⓡ", 330);
    double w = P("Ⓡ.w", 125);
    strip(P("Ⓡ.lx", 640), P("circled_b", 90), P("Ⓡ.lt", 520), 360, w);
}},
{0xFF08, [] {
    double v = P("（.v", 95), a = P("（.a", 60), t = P("（.t", 85), hw = t / 2 / std::sin(a * M_PI / 180);
    pen({{br - hw, bt, a + 180, t, 1}, {bl + v / 2, (bt + bb) / 2, 270, v}, {br - hw, bb, 360 - a, t, 1}}, {arcs("arc_wpar", nullptr, .6, .6)});
}},
{0xFF09, [] { mirrored(0xFF08); }},
{0xFFE1, [] {  // the pound of the menu font, further in
    double d = P("￡.dx", 92);
    size_t at = t_g->c.size();
    bl -= d, br -= d;
    kGlyphs.at(0xA3)();
    bl += d, br += d;
    each(at, [&](Pt& p) { p.x += d; }, false);
}},
