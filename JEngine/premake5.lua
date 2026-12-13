-- JEngine premake 스크립트
-- 사용법: 이 폴더에서 GenerateProjects.bat 실행 (또는 premake5 vs2026)
-- 생성된 .slnx / .vcxproj / .vcxproj.filters는 저장소에 올리지 않는다(.gitignore).
-- 솔루션 탐색기 필터는 디스크 폴더 구조를 그대로 따른다.

local ProjectDir = "JEngine"
local SourceDir  = ProjectDir .. "/Engine/Source"
local ThirdParty = ProjectDir .. "/ThirdParty"

workspace "JEngine"
	architecture "x86_64"
	configurations { "Debug", "Release" }
	startproject "JEngine"
	location "."

project "JEngine"
	location (ProjectDir)
	kind "ConsoleApp"
	language "C++"
	cppdialect "C++20"
	staticruntime "off"
	characterset "Unicode"

	-- UE의 Binaries / Intermediate 폴더에 대응
	targetdir ("Binaries/%{cfg.buildcfg}")
	objdir    ("Intermediate/%{cfg.buildcfg}")

	files
	{
		ProjectDir .. "/main.cpp",

		-- 엔진 소스: 폴더를 새로 만들어도 다시 생성하면 자동 포함
		SourceDir .. "/**.h",
		SourceDir .. "/**.cpp",

		-- ImGui: 코어 + 현재 쓰는 백엔드(Win32, DX11)만 빌드에 포함
		ThirdParty .. "/imgui/*.h",
		ThirdParty .. "/imgui/*.cpp",
		ThirdParty .. "/imgui/backends/imgui_impl_win32.*",
		ThirdParty .. "/imgui/backends/imgui_impl_dx11.*",
	}

	-- 모든 모듈의 Public 폴더를 포함 경로로 추가 (UE의 PublicIncludePaths에 대응)
	-- 예: #include "DynamicRHI.h", #include "D3D11DynamicRHI.h"
	for _, dir in ipairs(os.matchdirs(SourceDir .. "/*/*/Public")) do
		includedirs { dir }
	end

	includedirs
	{
		ThirdParty .. "/imgui",
		ThirdParty .. "/imgui/backends",
	}

	-- UE의 PublicSystemLibraries에 대응
	links { "d3d11", "dxgi", "d3dcompiler" }

	-- 소스에 한글 주석이 있으므로 UTF-8로 읽게 한다
	buildoptions { "/utf-8" }
	multiprocessorcompile "On"

	filter "system:windows"
		systemversion "latest"

	filter "configurations:Debug"
		defines { "_DEBUG" }
		runtime "Debug"
		symbols "On"

	filter "configurations:Release"
		defines { "NDEBUG" }
		runtime "Release"
		optimize "On"

	filter {}
