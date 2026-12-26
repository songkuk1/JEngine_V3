#include "DynamicRHI.h"

FDynamicRHI* GDynamicRHI = nullptr;

void RHIInit()
{
	GDynamicRHI = PlatformCreateDynamicRHI();

	GDynamicRHI->Init();


}

void RHIExit()
{
	if (GDynamicRHI == nullptr)
	{
		return;
	}

	GDynamicRHI->Shutdown();
	delete GDynamicRHI;
	GDynamicRHI = nullptr;
}

