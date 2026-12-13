#pragma once

#include <cstdint>

class FRHIViewport
{
public:
	virtual ~FRHIViewport() {}
	virtual void Resize(uint32_t Width, uint32_t Height) = 0;
	virtual void Present(bool bVSync) = 0;
};
