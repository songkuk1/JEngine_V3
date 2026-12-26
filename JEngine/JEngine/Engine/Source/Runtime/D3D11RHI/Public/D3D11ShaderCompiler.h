#pragma once
#include "CoreTypes.h"
#include "Containers/Array.h"

// HLSL 파일을 컴파일해 바이트코드를 OutCode에 담는다. 실패하면 이유를 창으로 띄우고 false를 반환한다
// Path는 실행할 때의 작업 디렉터리 기준이다
D3D11RHI_API bool CompileShaderFromFile(const wchar_t* Path, const char* EntryPoint, const char* Target, TArray<uint8>& OutCode);
