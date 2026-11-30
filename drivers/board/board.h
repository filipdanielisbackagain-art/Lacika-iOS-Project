/* SPDX-License-Identifier: MIT
 *
 * Lacika board information interface.
 *
 * The boot environment supplies these strings from verified platform data
 * (for example, a validated device tree). This interface deliberately does
 * not guess compatible strings, MMIO addresses, IRQs, or peripheral wiring.
 */
#ifndef LACIKA_BOARD_H
#define LACIKA_BOARD_H

#ifdef __cplusplus
extern "C" {
#endif

enum lacika_board_status {
	LACIKA_BOARD_OK = 0,
	LACIKA_BOARD_ERR_ARGUMENT = -1,
	LACIKA_BOARD_ERR_MISSING_IDENTITY = -2
};

struct lacika_boot_platform_info {
	const char *board_name;
	const char *compatible;
	const char *soc_name;
	const char *bootloader_version;
};

struct lacika_board_info {
	const char *board_name;
	const char *compatible;
	const char *soc_name;
	const char *bootloader_version;
};

/*
 * Validate and expose immutable identity supplied by the boot stage.
 * String storage remains owned by the caller and must outlive board_info.
 */
int lacika_board_identify(const struct lacika_boot_platform_info *platform,
			  struct lacika_board_info *board_info);

#ifdef __cplusplus
}
#endif

#endif /* LACIKA_BOARD_H */
