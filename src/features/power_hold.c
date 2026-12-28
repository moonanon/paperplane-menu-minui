/* SPDX-License-Identifier: GPL-3.0-or-later */
/* PaperPlane menu: Tap to power (power_hold.h). */
#include <errno.h>
#include <fcntl.h>
#include <spawn.h>
#include <stdatomic.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

#include "device_facts.h"
#include "power_hold.h"
#include "pp.h"

extern char **environ;

static const char *tool(void) { return pp_env("PP_PPHOLD", "/usr/sbin/pphold"); }

int pp_power_hold_available(void)
{
	static atomic_int known = -1;
	int k = atomic_load(&known);
	if (k < 0) {
		k = pp_cap.power_on_hold_ms > 0 && access(tool(), X_OK) == 0;
		atomic_store(&known, k);
	}
	return k;
}

void pp_power_hold_apply(int on)
{
	if (!pp_power_hold_available()) return;
	char ms[8], *argv[] = { (char *)tool(), ms, NULL };
	snprintf(ms, sizeof ms, "%d", on ? PP_HOLD_TAP_MS : pp_cap.power_on_hold_ms);
	posix_spawn_file_actions_t fa;
	posix_spawn_file_actions_init(&fa);
	for (int fd = 0; fd < 3; fd++) posix_spawn_file_actions_addopen(&fa, fd, "/dev/null", O_RDWR, 0);
	pid_t pid;
	int status = 0, err = posix_spawn(&pid, argv[0], &fa, NULL, argv, environ);
	posix_spawn_file_actions_destroy(&fa);
	if (err) {
		pp_log_event("power_hold", "ms=%s spawn=%d", ms, err);
		return;
	}
	while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {}
	pp_log_event("power_hold", "ms=%s rc=%d", ms, WIFEXITED(status) ? WEXITSTATUS(status) : -1);
}
