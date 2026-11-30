/* SPDX-License-Identifier: MIT */

#include "board.h"

int lacika_board_identify(const struct lacika_boot_platform_info *platform,
			  struct lacika_board_info *board_info)
{
	if (platform == 0 || board_info == 0)
		return LACIKA_BOARD_ERR_ARGUMENT;

	if (platform->board_name == 0 || platform->board_name[0] == '\0' ||
	    platform->compatible == 0 || platform->compatible[0] == '\0' ||
	    platform->soc_name == 0 || platform->soc_name[0] == '\0')
		return LACIKA_BOARD_ERR_MISSING_IDENTITY;

	/*
	 * Keep pointers to boot-owned, immutable strings. No hardware access
	 * occurs here; physical probing belongs in later, verified drivers.
	 */
	board_info->board_name = platform->board_name;
	board_info->compatible = platform->compatible;
	board_info->soc_name = platform->soc_name;
	board_info->bootloader_version = platform->bootloader_version;

	return LACIKA_BOARD_OK;
}
