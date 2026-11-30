/*
 * SPDX-License-Identifier: MIT
 *
 * Initial Lacika IOKit service integration point.
 *
 * This is an XNU-kernel C++ source file, not a standalone host program.
 * It requires the matching XNU IOKit headers and build registration.
 * It intentionally does not claim or perform hardware initialization yet.
 */

#include <IOKit/IOService.h>

class LacikaPlatformService : public IOService
{
	OSDeclareDefaultStructors(LacikaPlatformService)

public:
	bool start(IOService *provider) override;
	void stop(IOService *provider) override;
};

OSDefineMetaClassAndStructors(LacikaPlatformService, IOService)

bool LacikaPlatformService::start(IOService *provider)
{
	if (!IOService::start(provider))
		return false;

	/*
	 * Hardware-specific services will be attached only after the boot
	 * platform provider and Moto G60 device tree have been verified.
	 */
	return true;
}

void LacikaPlatformService::stop(IOService *provider)
{
	IOService::stop(provider);
}
