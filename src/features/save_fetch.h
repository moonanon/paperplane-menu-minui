/* SPDX-License-Identifier: GPL-3.0-or-later */
/* PaperPlane menu: another system's save for a game that has none here.
 *
 * A card may come from ArkOS, dArkOS, ArkOS4Clone, ROCKNIX, muOS, NextUI or MinUI, or have their folders copied onto it.
 * Before a game starts that has neither a save nor a state of ours, its save is looked for where those systems keep
 * theirs, on the card the game is on, and copied into its folder in Saves under our name. Once a game has a save here,
 * nothing replaces it. States are never copied: they only fit the core that wrote them.
 *
 * A save says neither its game nor its core, so each system has a rule (save_fetch.c g_rules): the cores whose files
 * ours reads, the lengths and marks they have, and what has to be changed. Of several the newest that passes is taken.
 * One that doesn't pass, or can't be read, is left out, and the game starts with a new save. */
#ifndef PP_SAVE_FETCH_H
#define PP_SAVE_FETCH_H

#include "systems.h"

enum pp_fetch { PP_FETCH_OK, PP_FETCH_FULL, PP_FETCH_FAILED };
/* Before rom, a game of sys, starts from its start. PP_FETCH_OK: it can start, with a copied save or without; else its
 * save is there but could not be written, and nothing is left of the copy. */
enum pp_fetch pp_save_fetch(const char *root, const struct pp_system *sys, const char *rom);

#endif
