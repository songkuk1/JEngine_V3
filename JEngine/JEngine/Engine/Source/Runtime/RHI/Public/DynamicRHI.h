#pragma once
#include <cstdint>

class FRHIViewport;

class FDynamicRHI
{

public:
	virtual ~FDynamicRHI() {}
	virtual void Init() = 0;
	virtual void Shutdown() = 0;
	virtual FRHIViewport* RHICreateViewport(void* WindowHandle, uint32_t W, uint32_t H) = 0;

};

extern FDynamicRHI* GDynamicRHI;
void RHIInit();
void RHIExit();

//어떤 FDynamicRHI을 상속받은 클래스를 new 할지를 결정해주는 함수
FDynamicRHI* PlatformCreateDynamicRHI();
