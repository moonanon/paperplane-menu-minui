/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Copyright (C) 2026 moonanon */
/* The plain lists (systems, games) drawn as MinUI draws them, on a 640x480 screen: 60 px rows, the selected name in a
 * pill of its own width, no title bar, the status and the button hints in dark pills. Included by ui.c. */
#include "mui_font.h"
#define MUI_PILL 60
#define MUI_PAD  20
#define MUI_IN   24 /* a pill's text from its end */
#define MUI_ROWS 6

static void mui_fonts(void)
{
	mui_f32.cov = (uint8_t *)(uintptr_t)mui_c32;
	mui_f24.cov = (uint8_t *)(uintptr_t)mui_c24;
	mui_f22.cov = (uint8_t *)(uintptr_t)mui_c22;
	mui_f20.cov = (uint8_t *)(uintptr_t)mui_c20;
}

/* The theme with this look is in force, on the screen size it is drawn for. */
static int mui_theme(void)
{
	return pp_screen.w == 640 && pp_screen.h == 480 && ui.set && ui.theme_known && !g_on_tv && pp_theme_is_mui(theme_id());
}

/* The screen draw_screen is about to draw is one of those lists. */
static int mui_on(void)
{
	if (!mui_theme() || ui.settings_open || ui.launching[0] || ui.busy[0] || pp_gc_checking() ||
	    pp_sw_active() || g_pick.on || g_lpick.on || g_fpick.on || ui.overlay == OV_POWERING)
		return 0;
	if (ui.depth == 0)
		return !ui.focus && atomic_load(&pp_startup.card) != CARD_MOUNT_FAILED && pp_ui_systems_known() && pp_startup.n_systems > 0 &&
		       !grid_view() && !art_view() && !art_waiting();
	const struct pp_dir *d = ui.stack[ui.depth - 1];
	return atomic_load(&d->state) == DIR_READY && d->list.count > 0 && !shelf_on();
}

/* A box with half-circle ends (a circle where w == h), smooth edges. */
static void mui_pill(int x, int y, int w, int h, pp_px c)
{
	const int r = h / 2;
	if (w < h) w = h;
	pp_fill(x + r, y, w - 2 * r, h, c);
	for (int j = 0; j < h; j++) {
		for (int i = 0; i < r; i++) {
			int in = 0;
			for (int s = 0; s < 16; s++) {
				const int dx = 8 * r - (8 * i + 2 * (s & 3) + 1), dy = 8 * r - (8 * j + 2 * (s >> 2) + 1);
				in += dx * dx + dy * dy <= 64 * r * r;
			}
			if (!in) continue;
			const int xs[2] = { x + i, x + w - 1 - i };
			for (int k = 0; k < 2; k++) {
				if (xs[k] < 0 || xs[k] >= pp_screen.w || y + j < 0 || y + j >= pp_screen.h) continue;
				pp_px *p = &pp_frame[(size_t)(y + j) * (size_t)pp_screen.w + (size_t)xs[k]];
				pp_px out = 0;
				for (int sh = 0; sh < 24; sh += 8)
					out |= ((((*p >> sh) & 255) * (unsigned)(16 - in) + ((c >> sh) & 255) * (unsigned)in) / 16) << sh;
				*p = out;
			}
		}
	}
}

static int mui_text_y(const struct pp_aafont *f, int y, int h) { return y + (h - f->ascent - f->descent) / 2; }

/* Shapes drawn smooth: 1 inside, from 4 x 4 points a pixel. */
static void mui_shape(int x, int y, int w, int h, int (*in)(float, float), pp_px c)
{
	for (int j = 0; j < h; j++)
		for (int i = 0; i < w; i++) {
			unsigned n = 0;
			for (int s = 0; s < 16; s++) n += (unsigned)in((float)i + (float)(2 * (s & 3) + 1) / 8, (float)j + (float)(2 * (s >> 2) + 1) / 8);
			if (!n || x + i < 0 || x + i >= pp_screen.w || y + j < 0 || y + j >= pp_screen.h) continue;
			pp_px *p = &pp_frame[(size_t)(y + j) * (size_t)pp_screen.w + (size_t)(x + i)], out = 0;
			for (int sh = 0; sh < 24; sh += 8) out |= ((((*p >> sh) & 255) * (16 - n) + ((c >> sh) & 255) * n) / 16) << sh;
			*p = out;
		}
}

static int mui_near(float x, float y, float ax, float ay, float bx, float by, float r)
{
	const float dx = bx - ax, dy = by - ay, l = dx * dx + dy * dy;
	float t = l > 0 ? ((x - ax) * dx + (y - ay) * dy) / l : 0;
	t = t < 0 ? 0 : t > 1 ? 1 : t;
	const float ex = x - ax - t * dx, ey = y - ay - t * dy;
	return ex * ex + ey * ey <= r * r;
}

static int mui_box(float x, float y, float x0, float y0, float x1, float y1, float r)
{
	if (x < x0 || x > x1 || y < y0 || y > y1) return 0;
	const float cx = x < x0 + r ? x0 + r : x > x1 - r ? x1 - r : x, cy = y < y0 + r ? y0 + r : y > y1 - r ? y1 - r : y;
	return (x - cx) * (x - cx) + (y - cy) * (y - cy) <= r * r + 0.01f;
}

/* Wi-Fi, 28 x 20: a dot and three arcs over it, a quarter circle each. */
static int mui_wifi_in(float x, float y)
{
	const float dx = x - 14, dy = 19 - y, d = dx * dx + dy * dy;
	if (dy < 0 || (dx < 0 ? -dx : dx) > dy * 1.02f) return 0;
	return d <= 4.2f * 4.2f || (d >= 6.6f * 6.6f && d <= 9.2f * 9.2f) || (d >= 11.6f * 11.6f && d <= 14.2f * 14.2f) ||
	       (d >= 16.4f * 16.4f && d <= 19 * 19);
}

/* Bluetooth, 14 x 20: the rune in one line. */
static int mui_bt_in(float x, float y)
{
	static const float v[6][2] = { { 2.5f, 6 }, { 11.5f, 14.3f }, { 7, 18.6f }, { 7, 1.4f }, { 11.5f, 5.7f }, { 2.5f, 14 } };
	for (int i = 0; i < 5; i++)
		if (mui_near(x, y, v[i][0], v[i][1], v[i + 1][0], v[i + 1][1], 1.15f)) return 1;
	return 0;
}

/* The battery, 34 x 20: its case, its terminal on the left. */
static int mui_batt_in(float x, float y)
{
	return (mui_box(x, y, 2, 0, 34, 20, 3.5f) && !mui_box(x, y, 4, 2, 32, 18, 1.5f)) || mui_box(x, y, 0, 6, 2, 14, 0.8f);
}

static int mui_bolt_in(float x, float y)
{
	/* two triangles, a lying bolt */
	return (x >= 7 && x <= 19 && y >= 9.4f - (x - 7) * 0.45f && y <= 11.2f && x <= 19 - (y < 9 ? 0 : (y - 9) * 0.6f)) ||
	       (x >= 17 && x <= 29 && y <= 10.6f + (29 - x) * 0.45f && y >= 8.8f && x >= 17 + (y > 11 ? 0 : (11 - y) * 0.6f));
}

/* Top right: a message or the clock, Bluetooth, Wi-Fi and the battery. Returns the pill's left edge. */
static int mui_status(void)
{
	const char *t = ui.osd[0] ? ui.osd : ui.clock;
	const enum pp_wifi_icon wifi = pp_wifi_icon_for(wifi_now());
	const enum pp_bt_icon bt = bt_icon();
	const int gap = 12;
	const int tw = t[0] ? pp_aa_width(&mui_f24, t) : 0;
	int w = 0;
	if (tw) w += tw + gap;
	if (bt != BT_ICON_NONE) w += 14 + gap;
	if (wifi != ICON_NONE) w += 28 + gap;
	if (ui.bat.valid) w += 34 + gap;
	if (!w) return pp_screen.w - MUI_PAD;
	w += 2 * 18 - gap;
	int x = pp_screen.w - MUI_PAD - w;
	const int left = x, y = MUI_PAD, iy = y + (MUI_PILL - 20) / 2;
	mui_pill(x, y, w, MUI_PILL, ROLE.panel);
	x += 18;
	if (tw) {
		pp_aa_text(&mui_f24, x, mui_text_y(&mui_f24, y, MUI_PILL), t, ui.osd[0] ? ROLE.warning : ROLE.text, 256);
		x += tw + gap;
	}
	if (bt != BT_ICON_NONE) { mui_shape(x, iy, 14, 20, mui_bt_in, bt == BT_ICON_CONNECTED ? ROLE.status : ROLE.line); x += 14 + gap; }
	if (wifi != ICON_NONE) { mui_shape(x, iy, 28, 20, mui_wifi_in, wifi == ICON_CONNECTED ? ROLE.status : ROLE.line); x += 28 + gap; }
	if (ui.bat.valid) {
		const int p = ui.bat.percent, low = p <= LOW_PERCENT && !pp_battery_plugged(&ui.bat);
		const pp_px c = low ? ROLE.battery_low : ROLE.status;
		mui_shape(x, iy, 34, 20, mui_batt_in, c);
		int fill = p * 24 / 100;
		if (p > 0 && fill < 2) fill = 2;
		if (ui.bat.status == BAT_CHARGING) mui_shape(x, iy, 34, 20, mui_bolt_in, c);
		else pp_fill(x + 30 - fill, iy + 4, fill, 12, c); /* filled from the right, as the terminal is on the left */
	}
	return left;
}

/* A button's name on its ROLE.text pill: MinUI's grey, or the background's colour where the grey does not read. */
static pp_px mui_key_text(void) { return pp_contrast(0x999999u, ROLE.text) >= 2.8 ? 0x999999u : ROLE.background; }

struct mui_hint { char key[16], word[40]; int w; };

/* One hint: its button in white (a circle for one letter), its word after it. */
static int mui_hint_w(const struct mui_hint *h)
{
	const int one = strlen(h->key) == 1;
	return (one ? 40 : pp_aa_width(&mui_f20, h->key) + 20) + 10 + pp_aa_width(&mui_f24, h->word);
}

static void mui_hint_group(const struct mui_hint *const *h, int n, int right, int y)
{
	if (!n) return;
	int w = 10 + 20, gap = 20;
	for (int i = 0; i < n; i++) w += h[i]->w;
	if (n > 1 && w + (n - 1) * gap > pp_screen.w - 2 * MUI_PAD) gap = (pp_screen.w - 2 * MUI_PAD - w) / (n - 1);
	w += (n - 1) * gap;
	int x = right ? pp_screen.w - MUI_PAD - w : MUI_PAD;
	mui_pill(x, y, w, MUI_PILL, ROLE.panel);
	x += 10;
	for (int i = 0; i < n; i++) {
		const int one = strlen(h[i]->key) == 1;
		const struct pp_aafont *f = one ? &mui_f24 : &mui_f20;
		const int kw = pp_aa_width(f, h[i]->key), bw = one ? 40 : kw + 20;
		mui_pill(x, y + 10, bw, 40, ROLE.text);
		pp_aa_text(f, x + (bw - kw) / 2, mui_text_y(f, y, MUI_PILL), h[i]->key, mui_key_text(), 256);
		x += bw + 10;
		x = pp_aa_text(&mui_f24, x, mui_text_y(&mui_f24, y, MUI_PILL), h[i]->word, ROLE.text, 256) + gap;
	}
}

/* The footer: a message in one pill, else the hints ("A Open    Start Settings"): the face buttons on the right, A
 * last, the others on the left as far as they fit. */
static void mui_footer(const char *hints)
{
	const int y = pp_screen.h - MUI_PAD - MUI_PILL, room = pp_screen.w - 2 * MUI_PAD;
	if (ui.banner[0]) {
		const int most = room - 2 * MUI_IN;
		int w = pp_aa_width(&mui_f24, ui.banner);
		if (w > most) w = most;
		mui_pill(MUI_PAD, y, w + 2 * MUI_IN, MUI_PILL, ROLE.panel);
		pp_aa_text_fit(&mui_f24, MUI_PAD + MUI_IN, mui_text_y(&mui_f24, y, MUI_PILL), most, ui.banner,
		               ui.toast ? ROLE.text : ROLE.warning, 256, 0);
		return;
	}
	struct mui_hint h[8];
	const struct mui_hint *r[8], *l[8];
	int n = 0, nr = 0, nl = 0, used = 0;
	for (const char *p = footer_hints(hints); *p && n < 8;) {
		const char *end = strstr(p, "  ");
		if (!end) end = p + strlen(p);
		const char *sp = memchr(p, ' ', (size_t)(end - p));
		if (sp) {
			snprintf(h[n].key, sizeof h[n].key, "%.*s", (int)(sp - p), p);
			snprintf(h[n].word, sizeof h[n].word, "%.*s", (int)(end - sp - 1), sp + 1);
			for (char *c = h[n].key; *c; c++) *c = (char)upper((unsigned char)*c);
			for (char *c = h[n].word; *c; c++) *c = (char)upper((unsigned char)*c);
			h[n].w = mui_hint_w(&h[n]);
			n++;
		} else if (n) { /* "Hold B  Back": a button of two words */
			char two[16];
			snprintf(two, sizeof two, "%.6s %.8s", h[n - 1].key, h[n - 1].word);
			memcpy(h[n - 1].key, two, sizeof two);
			snprintf(h[n - 1].word, sizeof h[0].word, "%.*s", (int)(end - p), p);
			for (char *c = h[n - 1].word; *c; c++) *c = (char)upper((unsigned char)*c);
			h[n - 1].w = mui_hint_w(&h[n - 1]);
		}
		p = end + strspn(end, " ");
	}
	for (int i = n - 1; i >= 0; i--)
		if (strlen(h[i].key) == 1) { r[nr++] = &h[i]; used += h[i].w + (nr > 1 ? 20 : 30); }
	for (int i = 0; i < n; i++) {
		if (strlen(h[i].key) == 1) continue;
		const int more = h[i].w + (nl ? 20 : 30 + (nr ? 12 : 0));
		if (used + more > room) break;
		used += more;
		l[nl++] = &h[i];
	}
	mui_hint_group(l, nl, 0, y);
	mui_hint_group(r, nr, 1, y);
}

/* A screen's title in a dark pill, the status opposite. */
static void mui_title(const char *text)
{
	const int most = mui_status() - 12 - MUI_PAD - 2 * MUI_IN;
	const struct pp_aafont *f = pp_aa_width(&mui_f32, text) <= most ? &mui_f32 : &mui_f24;
	int w = pp_aa_width(f, text);
	if (w > most) w = most;
	mui_pill(MUI_PAD, MUI_PAD, w + 2 * MUI_IN, MUI_PILL, ROLE.panel);
	pp_aa_text_fit(f, MUI_PAD + MUI_IN, mui_text_y(f, MUI_PAD, MUI_PILL), most, text, ROLE.text, 256, 0);
}

/* Settings' title: the tab's name between L1 and R1. */
static void mui_tabs(void)
{
	const char *name = pp_tr(g_tab_names[ui.set_tab]), *const key[2] = { "L1", "R1" };
	const int y = MUI_PAD, bw = pp_aa_width(&mui_f20, "R1") + 20, nw = pp_aa_width(&mui_f32, name);
	int x = MUI_PAD;
	mui_status();
	mui_pill(x, y, 10 + bw + 14 + nw + 14 + bw + 10, MUI_PILL, ROLE.panel);
	x += 10;
	for (int i = 0; i < 2; i++) {
		mui_pill(x, y + 10, bw, 40, ROLE.text);
		pp_aa_text(&mui_f20, x + (bw - pp_aa_width(&mui_f20, key[i])) / 2, mui_text_y(&mui_f20, y, MUI_PILL), key[i], mui_key_text(), 256);
		x += bw + 14;
		if (!i) x = pp_aa_text(&mui_f32, x, mui_text_y(&mui_f32, y, MUI_PILL), name, ROLE.text, 256) + 14;
	}
}

/* A 40 px row's name, the selected one black in a white pill. */
static void mui_label(int y, int selected, const char *label)
{
	const int most = pp_screen.w - 2 * (MUI_PAD + 12);
	if (!pp_aa_covers(&mui_f24, label)) {
		const int cols = (int)pp_utf8_cols(label, strlen(label)), cw = pp_font_body.w;
		if (selected) mui_pill(MUI_PAD, y, (cols * cw > most ? most : cols * cw) + 24, 40, ROLE.selected_row);
		pp_text_fit(&pp_font_body, MUI_PAD + 12, y + 8, most / cw, label, strlen(label), selected ? ROLE.selected_text : ROLE.text);
		return;
	}
	int w = pp_aa_width(&mui_f24, label);
	if (w > most) w = most;
	if (selected) mui_pill(MUI_PAD, y, w + 24, 40, ROLE.selected_row);
	pp_aa_text_fit(&mui_f24, MUI_PAD + 12, mui_text_y(&mui_f24, y, 40), most, label, selected ? ROLE.selected_text : ROLE.text, 256, 0);
}

/* A row's value at its right end ("  On" or "< On >": the footer names Left and Right). */
static void mui_value(int y, const char *text, int dim)
{
	char v[128];
	snprintf(v, sizeof v, "%s", text[0] == ' ' || text[0] == '<' ? text + 1 + (text[1] == ' ') : text);
	size_t n = strlen(v);
	if (text[0] == '<' && n >= 2 && !strcmp(v + n - 2, " >")) v[n - 2] = 0;
	const int most = 300, r = pp_screen.w - MUI_PAD - 14;
	if (!pp_aa_covers(&mui_f20, v)) {
		int cols = (int)pp_utf8_cols(v, strlen(v)), max = most / pp_font_body.w;
		if (cols > max) cols = max;
		pp_text_fit(&pp_font_body, r - cols * pp_font_body.w, y + 8, cols, v, strlen(v), ROLE.text);
		return;
	}
	int w = pp_aa_width(&mui_f20, v);
	if (w > most) w = most;
	pp_aa_text_fit(&mui_f20, r - w, mui_text_y(&mui_f20, y, 40), most, v, dim ? ROLE.line : ROLE.text, 256, 0);
}

/* The selected row's explanation, centred over the footer. */
static void mui_hint_line(const char *hint)
{
	const int most = pp_screen.w - 2 * MUI_PAD;
	if (!pp_aa_covers(&mui_f20, hint)) {
		const int cols = (int)pp_utf8_cols(hint, strlen(hint)), cw = pp_font_body.w, max = most / cw, n = cols < max ? cols : max;
		pp_text_fit(&pp_font_body, (pp_screen.w - n * cw) / 2, 369, max, hint, strlen(hint), ROLE.text_dim);
		return;
	}
	int w = pp_aa_width(&mui_f20, hint);
	if (w > most) w = most;
	pp_aa_text_fit(&mui_f20, (pp_screen.w - w) / 2, mui_text_y(&mui_f20, 364, 34), most, hint, ROLE.text_dim, 256, 0);
}

/* s from x in font a, only within [x0, x1). Returns its end. */
static int mui_run(const struct pp_aafont *a, int x, int y, const char *s, pp_px c, int x0, int x1)
{
	const char *p = s, *end = s + strlen(s);
	while (p < end) {
		uint32_t cp = pp_utf8_next(&p, end);
		if (cp < 32 || cp > 255) cp = cp == 0x2026 ? '.' : '?';
		const struct pp_aaglyph *g = &a->g[cp - 32];
		for (int j = 0; j < g->h; j++)
			for (int i = 0; i < g->w; i++) {
				const int px = x + g->bx + i, py = y + a->ascent - g->by + j;
				const unsigned k = a->cov[g->off + (unsigned)(j * g->w + i)];
				if (!k || px < x0 || px >= x1 || px < 0 || px >= pp_screen.w || py < 0 || py >= pp_screen.h) continue;
				pp_px *d = &pp_frame[(size_t)py * (size_t)pp_screen.w + (size_t)px], out = 0;
				for (int sh = 0; sh < 24; sh += 8) out |= ((((*d >> sh) & 255) * (255 - k) + ((c >> sh) & 255) * k) / 255) << sh;
				*d = out;
			}
		x += g->adv;
	}
	return x;
}

/* pp_marquee_box's: a list's selected name in its pill. */
static void mui_name_paint(const char *s, int x, int y, int w, int h, int off, pp_px fg, pp_px bg)
{
	pp_fill(x, y, w, h, bg);
	const int ty = mui_text_y(&mui_f32, y, h);
	if (off < 0) pp_aa_text_fit(&mui_f32, x, ty, w, s, fg, 256, 0);
	else mui_run(&mui_f32, x - off, ty, s, fg, x, x + w);
}

/* pp_text_alt: the other screens' text, laid out in the cell font's columns, in this look's font from the same place;
 * text that ends at the right margin or is centred on the screen stays so. */
static int mui_text_alt(const struct pp_font *f, int x, int y, int cols, const char *s, size_t bytes, pp_px c, int x0, int x1)
{
	char t[512];
	if (!bytes || bytes >= sizeof t) return 0;
	memcpy(t, s, bytes);
	t[bytes] = 0;
	if (!pp_aa_covers(&mui_f24, t)) return 0;
	const int room = cols * f->w, clip = x0 > 0 || x1 < pp_screen.w;
	/* One size for one cell font, so that rows look alike: a run a little wider than its columns goes a little over
	 * them, and the run that follows at its columns' end follows it (last). */
	static struct { int end, y, at; } last;
	const struct pp_aafont *a = f->h >= 32 ? &mui_f32 : f->h >= 24 ? &mui_f22 : &mui_f20;
	int w = pp_aa_width(a, t);
	if (w > room + 24 && a == &mui_f32) w = pp_aa_width(a = &mui_f22, t);
	if (w > room + 24 && a == &mui_f22) w = pp_aa_width(a = &mui_f20, t);
	const int cell_x = x;
	if (!clip && last.y == y && last.end == x && x > 0) x = last.at;
	last.y = y;
	last.end = cell_x + room;
	const int right = pp_screen.w - LAY.margin - (cell_x + room), mid = 2 * cell_x + room - pp_screen.w;
	if (!clip && (right == 0 || right == LAY.scroll_room)) x += room - w;
	else if (!clip && mid >= -2 && mid <= 2) x += (room - w) / 2;
	y += (f->h - a->ascent - a->descent) / 2;
	last.at = mui_run(a, x, y, t, c, x0, x1);
	return 1;
}

static void mui_use(int on)
{
	mui_fonts();
	pp_layout_mui = pp_chrome_pill = on;
	pp_text_alt = on ? mui_text_alt : NULL;
}

static void mui_list(int sel, int top, int n)
{
	pp_marquee_hide();
	const int status = mui_status();
	for (int row = 0; row < MUI_ROWS && top + row < n; row++) {
		const int i = top + row, y = MUI_PAD + row * MUI_PILL, on = i == sel;
		size_t shown;
		int is_dir;
		const char *nm = view_name(i, &shown, &is_dir);
		char name[512];
		snprintf(name, sizeof name, "%.*s", (int)shown, nm);
		const int most = (row ? pp_screen.w - MUI_PAD : status - 12) - MUI_PAD - 2 * MUI_IN, x = MUI_PAD + MUI_IN;
		const pp_px c = on ? ROLE.selected_text : ROLE.text;
		if (pp_aa_covers(&mui_f32, name)) {
			int w = pp_aa_width(&mui_f32, name);
			const int over = w - most;
			if (w > most) w = most;
			if (on) mui_pill(MUI_PAD, y, w + 2 * MUI_IN, MUI_PILL, ROLE.selected_row);
			if (on && over > 0) pp_marquee_box(x, y + 8, most, MUI_PILL - 16, name, over, 72, c, ROLE.selected_row, mui_name_paint);
			else pp_aa_text_fit(&mui_f32, x, mui_text_y(&mui_f32, y, MUI_PILL), most, name, c, 256, 0);
		} else { /* Japanese and the like: the menu's own font has them */
			const int cw = pp_font_body.w, max = most / cw;
			int cols = (int)pp_utf8_cols(name, shown);
			if (cols > max) cols = max;
			if (on) mui_pill(MUI_PAD, y, cols * cw + 2 * MUI_IN, MUI_PILL, ROLE.selected_row);
			const int ty = y + (MUI_PILL - pp_font_body.h) / 2;
			if (on) pp_marquee_text(x, ty, max, name, strlen(name), c, ROLE.selected_row);
			else pp_text_fit(&pp_font_body, x, ty, max, name, strlen(name), c);
		}
	}
}
