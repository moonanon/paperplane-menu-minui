/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Another system's save for a game (src/features/save_fetch.h) on a folder that stands for GAMES (tests/test_save_fetch.py).
 *   save_fetch_check ROOT WORD...   each word in turn:
 *     fetch KEY PATH    before a start of the game at PATH, below ROOT: ok, full or failed
 *     folders KEY PATH  its save folder and its state folder, below ROOT
 *     newer KEY PATH    why its save counts more than its exit state, or "-" */
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gamescard.h"
#include "netapps.h"
#include "pp.h"
#include "save_fetch.h"
#include "save_note.h"
#include "saves_layout.h"
#include "worker.h"

const char *pp_games_root(void) { return NULL; }
void pp_worker_wake_ui(void) { }
atomic_int pp_diag_flag;
int pp_netapp_read(enum pp_netapp app) { return app < 0; }
void pp_netapps_card_stop(void) { }

static const struct pp_system *by_key(const char *key)
{
	for (int i = 0; i < pp_system_count; i++)
		if (!strcmp(pp_systems[i].key, key)) return &pp_systems[i];
	exit(2);
}

int main(int argc, char **argv)
{
	static const char *const said[] = { "ok", "full", "failed" };
	struct pp_gc_news news;
	const char *root = argv[1];
	if (getenv("PP_GAMESCARD_DEV")) pp_gc_start(root, &news);
	for (int i = 2; i + 2 < argc; i += 3) {
		const struct pp_system *sys = by_key(argv[i + 1]);
		char rom[1400], a[1400], b[1400];
		snprintf(rom, sizeof rom, "%s/%s", root, argv[i + 2]);
		if (!strcmp(argv[i], "fetch")) {
			printf("fetch %s\n", said[pp_save_fetch(root, sys, rom)]);
		} else if (!strcmp(argv[i], "folders")) {
			if (pp_saves_dirs(root, sys, rom, a, sizeof a, b, sizeof b) != 0) return 3;
			printf("folders %s %s\n", a + strlen(root) + 1, b + strlen(root) + 1);
		} else if (!strcmp(argv[i], "newer")) {
			pp_exit_state_path(root, sys, rom, 0, a, sizeof a);
			const char *why = pp_sn_newer(NULL, root, sys, rom, a);
			printf("newer %s\n", why ? why : "-");
		} else {
			return 2;
		}
	}
	return 0;
}
