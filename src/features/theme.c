/* SPDX-License-Identifier: GPL-3.0-or-later */
/* PaperPlane menu: colour roles, palettes, accent presets and their rules (theme.h). */
#include <math.h>

#include "lang.h"
#include "theme.h"

const char *const pp_role_names[PP_ROLE_COUNT] = {
	"background", "panel", "text", "text_dim", "line", "border", "warning", "status", "charging", "battery_low", "bolt",
	"toggle", "title_text", "selected_text", "accent", "selected_row", "title_line", "hint_key",
};

/* Green is the default. The first PP_ACCENT_OWN are PaperPlane's: dark enough for white text (4.5:1 or more,
 * tests/unit/theme_test.c) and bright enough to stand out on its own backgrounds. The others are popular terminal
 * schemes', light ones too: pp_roles_resolve picks their text and keeps them off the background. Names of schemes are
 * not translated. */
const struct pp_accent pp_accents[PP_ACCENT_COUNT] = {
	{ "blue",   N_("Blue"),   0x2B5FB8u },
	{ "teal",   N_("Teal"),   0x0F766Eu },
	{ "green",  N_("Green"),  0x15803Du },
	{ "amber",  N_("Amber"),  0xB45309u },
	{ "rose",   N_("Rose"),   0xBE123Cu },
	{ "violet", N_("Violet"), 0x6D28D9u },
	{ "catppuccin-mauve", "Catppuccin Mauve", 0xCBA6F7u },
	{ "catppuccin-peach", "Catppuccin Peach", 0xFAB387u },
	{ "dracula-purple",   "Dracula Purple",   0xBD93F9u },
	{ "dracula-pink",     "Dracula Pink",     0xFF79C6u },
	{ "nord-frost",       "Nord Frost",       0x88C0D0u },
	{ "gruvbox-orange",   "Gruvbox Orange",   0xFE8019u },
	{ "gruvbox-yellow",   "Gruvbox Yellow",   0xFABD2Fu },
	{ "solarized-blue",   "Solarized Blue",   0x268BD2u },
	{ "solarized-cyan",   "Solarized Cyan",   0x2AA198u },
	{ "tokyo-night-blue", "Tokyo Night Blue", 0x7AA2F7u },
	{ "rose-pine-rose",   "Rosé Pine Rose",   0xEBBCBAu },
	{ "one-dark-green",   "One Dark Green",   0x98C379u },
	{ "ayu-gold",         "Ayu Gold",         0xE6B450u },
	{ "ayu-orange",       "Ayu Orange",       0xFF8F40u },
	{ "synthwave-pink",   "Synthwave Pink",   0xFF7EDBu },
	{ "synthwave-cyan",   "Synthwave Cyan",   0x36F9F6u },
};

/* Charcoal is the menu's first look. The others keep its layout of greys: the panel a step off the background, the
 * secondary text half way to it. The border is the line's colour and the title text the text's. */
#define BASE(bg_, panel_, text_, dim_, line_, warn_, status_, charge_, low_, bolt_, toggle_)                            \
	{ .background = bg_, .panel = panel_, .text = text_, .text_dim = dim_, .line = line_, .border = line_,             \
	  .warning = warn_, .status = status_, .charging = charge_, .battery_low = low_, .bolt = bolt_, .toggle = toggle_, \
	  .title_text = text_, .selected_text = 0xFFFFFFu }
const struct pp_palette pp_palettes[PP_BG_COUNT] = {
	{ "charcoal", N_("Charcoal"), BASE(0x101419u, 0x1C232Cu, 0xE8EAEDu, 0x8A94A0u, 0x4A5563u, 0xF2C14Eu, 0xC8CDD3u, 0x4CC36Au,
	                                   0xE5534Bu, 0xFFFFFFu, 0x4A5563u) },
	{ "black", N_("Black"), BASE(0x000000u, 0x15181Cu, 0xE8EAEDu, 0x8A94A0u, 0x434B57u, 0xF2C14Eu, 0xC8CDD3u, 0x4CC36Au,
	                             0xE5534Bu, 0xFFFFFFu, 0x4A5563u) },
	{ "slate", N_("Slate"), BASE(0x1B2330u, 0x263040u, 0xEEF0F3u, 0x9AA4B0u, 0x556173u, 0xF2C14Eu, 0xCDD3DAu, 0x5ACF78u,
	                             0xF0645Cu, 0xFFFFFFu, 0x556173u) },
	{ "white", N_("White"), BASE(0xFFFFFFu, 0xECEEF1u, 0x1B1F24u, 0x59626Du, 0xA7AFB9u, 0x8F5B00u, 0x4D5560u, 0x1D7A35u,
	                             0xC0352Cu, 0x1B1F24u, 0x5F6B7Au) },
	{ "beige", N_("Beige"), BASE(0xF1E8D6u, 0xE2D6BEu, 0x2A231Au, 0x5E5446u, 0xA5987Bu, 0x7F4F00u, 0x52493Cu, 0x186A2Eu,
	                             0xB02F26u, 0x2A231Au, 0x6B5F4Bu) },
	{ "sand", N_("Sand"), BASE(0xDCC9A3u, 0xCAB996u, 0x2A231Au, 0x4A4237u, 0x8D8168u, 0x643E00u, 0x453D32u, 0x135424u,
	                           0x9D2A22u, 0x2A231Au, 0x6B5F4Bu) },
	/* Popular terminal schemes, in their own colours, some moved towards the text so that they read here. */
	{ "catppuccin-mocha", "Catppuccin Mocha",
	  BASE(0x1E1E2Eu, 0x313244u, 0xCDD6F4u, 0xA6ADC8u, 0x6C7086u, 0xF9E2AFu,
	       0xBAC2DEu, 0xA6E3A1u, 0xF38BA8u, 0xCDD6F4u, 0x45475Au) },
	{ "catppuccin-latte", "Catppuccin Latte",
	  BASE(0xEFF1F5u, 0xE6E9EFu, 0x4C4F69u, 0x5C5F77u, 0x9CA0B0u, 0x786252u,
	       0x5C5F77u, 0x476F50u, 0xD20F39u, 0x4C4F69u, 0x5C5F77u) },
	{ "dracula", "Dracula",
	  BASE(0x282A36u, 0x343746u, 0xF8F8F2u, 0x96A1BFu, 0x6272A4u, 0xF1FA8Cu,
	       0xF8F8F2u, 0x50FA7Bu, 0xFF5555u, 0xF8F8F2u, 0x44475Au) },
	{ "nord", "Nord",
	  BASE(0x2E3440u, 0x3B4252u, 0xECEFF4u, 0xD8DEE9u, 0x616E88u, 0xEBCB8Bu,
	       0xE5E9F0u, 0xA3BE8Cu, 0xC87D86u, 0xECEFF4u, 0x4C566Au) },
	{ "gruvbox-dark", "Gruvbox Dark",
	  BASE(0x282828u, 0x3C3836u, 0xEBDBB2u, 0xBDAE93u, 0x7C6F64u, 0xFABD2Fu,
	       0xD5C4A1u, 0xB8BB26u, 0xFB4934u, 0xEBDBB2u, 0x504945u) },
	{ "gruvbox-light", "Gruvbox Light",
	  BASE(0xFBF1C7u, 0xEBDBB2u, 0x3C3836u, 0x665C54u, 0xA89984u, 0x785725u,
	       0x504945u, 0x67621Au, 0x9D0006u, 0x3C3836u, 0x665C54u) },
	{ "solarized-dark", "Solarized Dark",
	  BASE(0x002B36u, 0x073642u, 0xEEE8D5u, 0x93A1A1u, 0x586E75u, 0xBE9720u,
	       0xEEE8D5u, 0x95A520u, 0xDE4440u, 0xEEE8D5u, 0x586E75u) },
	{ "solarized-light", "Solarized Light",
	  BASE(0xFDF6E3u, 0xEEE8D5u, 0x073642u, 0x546B72u, 0x93A1A1u, 0x6F681Au,
	       0x586E75u, 0x53711Au, 0xDC322Fu, 0x073642u, 0x586E75u) },
	{ "tokyo-night", "Tokyo Night",
	  BASE(0x1A1B26u, 0x24283Bu, 0xC0CAF5u, 0x9AA5CEu, 0x565F89u, 0xE0AF68u,
	       0xA9B1D6u, 0x9ECE6Au, 0xF7768Eu, 0xC0CAF5u, 0x414868u) },
	{ "rose-pine", "Rosé Pine",
	  BASE(0x191724u, 0x26233Au, 0xE0DEF4u, 0x908CAAu, 0x6E6A86u, 0xF6C177u,
	       0xE0DEF4u, 0x9CCFD8u, 0xEB6F92u, 0xE0DEF4u, 0x403D52u) },
	{ "one-dark", "One Dark",
	  BASE(0x282C34u, 0x31353Fu, 0xD7DAE0u, 0xABB2BFu, 0x5C6370u, 0xE5C07Bu,
	       0xABB2BFu, 0x98C379u, 0xE06C75u, 0xD7DAE0u, 0x4B5263u) },
	{ "ayu-dark", "Ayu Dark",
	  BASE(0x0B0E14u, 0x131721u, 0xBFBDB6u, 0x8A8986u, 0x565B66u, 0xE6B450u,
	       0xBFBDB6u, 0xAAD94Cu, 0xD95757u, 0xBFBDB6u, 0x3D424Du) },
	{ "ayu-mirage", "Ayu Mirage",
	  BASE(0x1F2430u, 0x282E3Bu, 0xCCCAC2u, 0x9B9D9Fu, 0x707A8Cu, 0xFFCC66u,
	       0xCCCAC2u, 0xD5FF80u, 0xFF6666u, 0xCCCAC2u, 0x4A5163u) },
	{ "ayu-light", "Ayu Light",
	  BASE(0xF8F9FAu, 0xEBEEF0u, 0x5C6166u, 0x5C6166u, 0xA6ABB0u, 0x856028u,
	       0x5C6166u, 0x577400u, 0xE65050u, 0x5C6166u, 0x5C6166u) },
	{ "synthwave-84", "Synthwave '84",
	  BASE(0x262335u, 0x34294Fu, 0xFFFFFFu, 0xB6B1B1u, 0x6D5F99u, 0xFEDE5Du,
	       0xFFFFFFu, 0x72F1B8u, 0xFE4450u, 0xFFFFFFu, 0x495495u) },
};
#undef BASE

static double lin(unsigned c)
{
	double x = c / 255.0;
	return x <= 0.03928 ? x / 12.92 : pow((x + 0.055) / 1.055, 2.4);
}

double pp_luminance(pp_px c) { return 0.2126 * lin((c >> 16) & 255) + 0.7152 * lin((c >> 8) & 255) + 0.0722 * lin(c & 255); }

double pp_contrast(pp_px a, pp_px b)
{
	double la = pp_luminance(a), lb = pp_luminance(b);
	return la > lb ? (la + 0.05) / (lb + 0.05) : (lb + 0.05) / (la + 0.05);
}

int pp_dark(pp_px c) { return pp_luminance(c) < 0.18; }

pp_px pp_mix(pp_px a, pp_px b, int permille)
{
	pp_px out = 0;
	for (int sh = 0; sh <= 16; sh += 8) {
		int x = (int)((a >> sh) & 255), y = (int)((b >> sh) & 255), d = (y - x) * permille;
		int v = x + (d >= -500 ? (d + 500) / 1000 : -((-d - 500 + 999) / 1000)); /* floor((d + 500) / 1000) */
		out |= (pp_px)(v < 0 ? 0 : v > 255 ? 255 : v) << sh;
	}
	return out;
}

pp_px pp_hint_key(pp_px accent, pp_px background, pp_px panel)
{
	const pp_px to = pp_dark(background) ? 0xFFFFFFu : 0x000000u;
	for (int s = 0; s <= 1000; s += 50) {
		pp_px c = pp_mix(accent, to, s);
		if (pp_contrast(c, background) >= 4.6 && pp_contrast(c, panel) >= 4.6) return c;
	}
	return to;
}

pp_px pp_synopsis_colour(pp_px text, pp_px background)
{
	for (int s = 200; s > 0; s -= 50) {
		const pp_px c = pp_mix(text, background, s);
		if (pp_contrast(c, background) >= 4.5) return c;
	}
	return text;
}

pp_px pp_rating_gold(pp_px background)
{
	const int dark = pp_dark(background);
	const pp_px gold = dark ? 0xF5C518u : 0xB07800u, to = dark ? 0xFFFFFFu : 0x000000u;
	for (int s = 0; s <= 1000; s += 50) {
		const pp_px c = pp_mix(gold, to, s);
		if (pp_contrast(c, background) >= 3.0) return c;
	}
	return to;
}

void pp_roles_hangar(struct pp_roles *out)
{
	*out = pp_palettes[PP_BG_DEFAULT].r;
	out->accent = out->selected_row = out->title_line = pp_accents[PP_ACCENT_DEFAULT].colour;
	out->hint_key = pp_hint_key(out->accent, out->background, out->panel);
}

void pp_roles_derive(struct pp_roles *r, unsigned given)
{
	struct pp_roles h;
	pp_roles_hangar(&h);
#define GIVEN(id) ((given >> (id)) & 1u)
	/* A role not given starts as Hangar's, so a rule's missing inputs are Hangar's. */
	for (int i = 0; i < PP_ROLE_COUNT; i++)
		if (!GIVEN(i)) pp_role_set(r, i, pp_role_get(&h, i));
	const int bt = GIVEN(PR_BACKGROUND) || GIVEN(PR_TEXT);
	if (!GIVEN(PR_PANEL) && bt) r->panel = pp_mix(r->background, r->text, 80);
	if (!GIVEN(PR_TEXT_DIM) && bt) {
		int s = 400;
		r->text_dim = pp_mix(r->text, r->background, s);
		while (s > 0 && (pp_contrast(r->text_dim, r->background) < 4.5 || pp_contrast(r->text_dim, r->panel) < 4.5)) {
			s -= 50;
			r->text_dim = pp_mix(r->text, r->background, s);
		}
	}
	if (!GIVEN(PR_LINE) && bt) r->line = pp_mix(r->text, r->background, 700);
	if (!GIVEN(PR_BORDER) && bt) r->border = pp_mix(r->text, r->background, 700);
	if (!GIVEN(PR_STATUS) && bt) r->status = pp_mix(r->text, r->background, 150);
	if (!GIVEN(PR_TITLE_TEXT)) r->title_text = r->text;
	if (GIVEN(PR_BACKGROUND)) {
		const struct pp_roles *p = &pp_palettes[pp_dark(r->background) ? PP_BG_DEFAULT : PP_BG_WHITE].r;
		static const int status_roles[] = { PR_WARNING, PR_CHARGING, PR_BATTERY_LOW, PR_BOLT, PR_TOGGLE };
		for (unsigned i = 0; i < sizeof status_roles / sizeof status_roles[0]; i++)
			if (!GIVEN(status_roles[i])) pp_role_set(r, status_roles[i], pp_role_get(p, status_roles[i]));
	}
	if (!GIVEN(PR_SELECTED_ROW)) r->selected_row = r->accent;
	if (!GIVEN(PR_TITLE_LINE)) r->title_line = r->accent;
	if (!GIVEN(PR_SELECTED_TEXT))
		r->selected_text = pp_contrast(0x000000u, r->selected_row) > pp_contrast(0xFFFFFFu, r->selected_row) ? 0x000000u : 0xFFFFFFu;
	if (!GIVEN(PR_HINT_KEY)) r->hint_key = pp_hint_key(r->accent, r->background, r->panel);
#undef GIVEN
}

/* Black or white, whichever reads better on c. */
static pp_px text_on(pp_px c) { return pp_contrast(0x000000u, c) > pp_contrast(0xFFFFFFu, c) ? 0x000000u : 0xFFFFFFu; }

void pp_roles_resolve(const struct pp_roles *theme, int background, int accent, struct pp_roles *out)
{
	struct pp_roles r = *theme;
	if (background != PP_SET_THEME) {
		const struct pp_roles *p = &pp_palettes[background >= 0 && background < PP_BG_COUNT ? background : PP_BG_DEFAULT].r;
		for (int i = 0; i < PP_ROLE_BASE; i++) pp_role_set(&r, i, pp_role_get(p, i));
	}
	if (accent != PP_SET_THEME) {
		const pp_px preset = pp_accents[accent >= 0 && accent < PP_ACCENT_COUNT ? accent : PP_ACCENT_DEFAULT].colour;
		pp_px c = preset;
		for (int s = 50; s <= 1000 && pp_contrast(c, r.background) < 1.8; s += 50) c = pp_mix(preset, r.text, s);
		r.accent = r.selected_row = r.title_line = c;
		r.selected_text = pp_contrast(0xFFFFFFu, c) >= 4.5 ? 0xFFFFFFu : text_on(c);
	} else if (background != PP_SET_THEME && pp_contrast(r.selected_text, r.selected_row) < 3) {
		/* The palette's white text on a theme's own light row. A row in the theme's text colour stays the text's: the
		 * palette's text and background, turned round. */
		if (theme->accent == theme->text || pp_contrast(r.accent, r.background) < 3) r.accent = r.text;
		if (theme->title_line == theme->text || pp_contrast(r.title_line, r.background) < 3) r.title_line = r.text;
		if (theme->selected_row == theme->text || pp_contrast(r.selected_row, r.background) < 3) r.selected_row = r.text;
		r.selected_text = r.selected_row == r.text ? r.background : text_on(r.selected_row);
	}
	/* The keyboard's key that is on, in selected_text too: nearer the row where that is dark. */
	if (r.selected_text != theme->selected_text || background != PP_SET_THEME) {
		const pp_px toggle = r.toggle;
		for (int s = 50; s <= 1000 && pp_contrast(r.selected_text, r.toggle) < 4.5; s += 50) r.toggle = pp_mix(toggle, r.selected_row, s);
	}
	if (background != PP_SET_THEME || accent != PP_SET_THEME) r.hint_key = pp_hint_key(r.accent, r.background, r.panel);
	*out = r;
}

struct pp_roles pp_role = {
	.background = 0x101419u, .panel = 0x1C232Cu, .text = 0xE8EAEDu, .text_dim = 0x8A94A0u, .line = 0x4A5563u,
	.border = 0x4A5563u, .warning = 0xF2C14Eu, .status = 0xC8CDD3u, .charging = 0x4CC36Au, .battery_low = 0xE5534Bu,
	.bolt = 0xFFFFFFu, .toggle = 0x4A5563u, .title_text = 0xE8EAEDu, .selected_text = 0xFFFFFFu, .accent = 0x15803Du,
	.selected_row = 0x15803Du, .title_line = 0x15803Du, .hint_key = 0x50A06Eu,
};

void pp_roles_use(const struct pp_roles *r) { pp_role = *r; }
