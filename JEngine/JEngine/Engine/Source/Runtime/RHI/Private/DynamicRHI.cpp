#include "DynamicRHI.h"

void RHIInit()
{
	GDynamicRHI = PlatformCreateDynamicRHI();
	
	GDynamicRHI->Init();


}

FDynamicRHI* PlatformCreateDynamicRHI()
{
	//현재는 운영체제별 선택을 지원하지 않는다.
	//다른 그래픽스 API를 사용하게 된다면, 커맨드 라인을 통해 분기하여 선택하도록 한다.
	return  new FD3D11DynamicRHI();;
}
