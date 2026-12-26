#include "D3D11ShaderCompiler.h"
#include <Windows.h>
#include <d3dcompiler.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

bool CompileShaderFromFile(const wchar_t* Path, const char* EntryPoint, const char* Target, TArray<uint8>& OutCode)
{
	UINT Flags = D3DCOMPILE_ENABLE_STRICTNESS;
#if defined(_DEBUG)
	Flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

	ComPtr<ID3DBlob> Code;
	ComPtr<ID3DBlob> Errors;
	HRESULT hr = D3DCompileFromFile(
		Path, nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE,
		EntryPoint, Target, Flags, 0,
		Code.GetAddressOf(), Errors.GetAddressOf());

	if (FAILED(hr))
	{
		if (Errors)   // HLSL 문법 오류: 몇 번째 줄인지 들어 있다
		{
			MessageBoxA(nullptr, static_cast<const char*>(Errors->GetBufferPointer()), "Shader Compile Error", MB_OK | MB_ICONERROR);
		}
		else          // 컴파일 전에 실패: 대부분 파일을 못 찾은 경우다
		{
			MessageBoxW(nullptr, Path, L"셰이더 파일을 열 수 없다", MB_OK | MB_ICONERROR);
		}
		return false;
	}

	const uint8* Bytes = static_cast<const uint8*>(Code->GetBufferPointer());
	OutCode.assign(Bytes, Bytes + Code->GetBufferSize());
	return true;
}
