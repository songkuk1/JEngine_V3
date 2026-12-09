#pragma once


class FDynamicRHI
{

public:
	virtual ~FDynamicRHI() = 0;
	virtual Init() = 0;
	

};

extern FDynamicRHI* GDynamicRHI;
void RHIInit();
void RHIExit();

//어떤 FDynamicRHI을 상속받은 클래스를 new 할지를 결정해주는 함수
FDynamicRHI* PlatformCreateDynamicRHI();