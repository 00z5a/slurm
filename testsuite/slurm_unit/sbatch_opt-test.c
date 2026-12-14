/*****************************************************************************\
 *  sbatch_opt-test.c - Test splitting of #SBATCH directives into arguments.
 *****************************************************************************
 *  Copyright (c) 2026 Dezhen Lu. All rights reserved.
 *
 *  This file is part of Slurm, a resource management program.
 *  For details, see <https://slurm.schedmd.com/>.
 *
 *  Slurm is free software; you can redistribute it and/or modify it under
 *  the terms of the GNU General Public License as published by the Free
 *  Software Foundation; either version 2 of the License, or (at your option)
 *  any later version.
 *
 *  Slurm is distributed in the hope that it will be useful, but WITHOUT ANY
 *  WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 *  FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more
 *  details.
 *
 *  You should have received a copy of the GNU General Public License along
 *  with Slurm; if not, write to the Free Software Foundation, Inc.,
 *  51 Franklin Street, Fifth Floor, Boston, MA 02110-1301  USA.
\*****************************************************************************/

#include "config.h"

#include <stdlib.h>

#include "src/sbatch/opt.c"

/* Included production headers may define NDEBUG in release builds. */
#undef NDEBUG
#include <assert.h>

/*
 * Split a directive the way _opt_batch_script() does and compare the result.
 * IN directive - text following "#SBATCH"
 * IN expected - NULL terminated list of arguments
 */
static void _check(const char *directive, const char **expected)
{
	/* get_argument() may write to the line */
	char *line = xstrdup(directive);
	char *ptr = line;
	char *argument;
	int skipped = 0, i = 0;

	while ((argument = get_argument("test", 1, ptr, &skipped))) {
		assert(expected[i]);
		assert(!xstrcmp(argument, expected[i]));
		xfree(argument);
		ptr += skipped;
		i++;
	}
	assert(!expected[i]);
	xfree(line);
}

#define CHECK(directive, ...) \
	_check(directive, (const char *[]) { __VA_ARGS__, NULL })

int main(void)
{
	CHECK(" --comment \"\" --time=5", "--comment", "", "--time=5");
	CHECK(" -A '' -p debug", "-A", "", "-p", "debug");
	CHECK(" -J \"\"", "-J", "");
	CHECK(" -J \"\" # comment", "-J", "");
	CHECK(" --comment=\"\" -N1", "--comment=", "-N1");
	CHECK(" -J name\"\" -N1 # \"\"", "-J", "name", "-N1");

	return 0;
}
