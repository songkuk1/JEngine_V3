-- JEngine premake 스크립트
-- 사용법: 이 폴더에서 GenerateProjects.bat 실행 (또는 premake5 vs2026)
-- 생성된 .slnx / .vcxproj / .vcxproj.filters는 저장소에 올리지 않는다(.gitignore).
-- 솔루션 탐색기 필터는 디스크 폴더 구조를 그대로 따른다.
--
-- 구조 (UE의 에디터 빌드처럼 엔진은 DLL, 진입점은 exe)
--   JEngine        : SharedLib  -> Binaries/<Config>/JEngine.dll (+ JEngine.lib 임포트 라이브러리)
--   JEngineEditor  : ConsoleApp -> Binaries/<Config>/JEngineEditor.exe, JEngine을 링크한다

local EngineDir  = "JEngine"
local EditorDir  = "JEngineEditor"
local SourceDir  = EngineDir .. "/Engine/Source"
local ThirdParty = EngineDir .. "/ThirdParty"

-- 엔진 모듈 = Engine/Source/<Runtime|Editor|...>/<Module> 폴더
-- UE의 UBT가 모듈마다 <MODULE>_API를 정의하는 것과 같이 RHI -> RHI_API, D3D11RHI -> D3D11RHI_API를 만든다.
local EngineModules = {}
for _, dir in ipairs(os.matchdirs(SourceDir .. "/*/*")) do
	table.insert(EngineModules, path.getname(dir))
end

-- 엔진 DLL을 빌드할 때는 export, DLL을 쓰는 쪽에서는 import
local function ModuleApiDefines(Spec)
	local Result = {}
	for _, Module in ipairs(EngineModules) do
		table.insert(Result, string.upper(Module) .. "_API=" .. Spec)
	end
	return Result
end

-- 모든 모듈의 Public 폴더 (UE의 PublicIncludePaths에 대응)
local function EnginePublicIncludes()
	for _, dir in ipairs(os.matchdirs(SourceDir .. "/*/*/Public")) do
		includedirs { dir }
	end
end

-- 두 프로젝트가 공유하는 설정
local function CommonSettings()
	language "C++"
	cppdialect "C++20"
	-- DLL 경계를 넘어 new/delete가 오가므로 CRT를 반드시 공유(/MD)한다
	staticruntime "off"
	characterset "Unicode"

	-- UE의 Binaries / Intermediate 폴더에 대응
	-- exe와 dll은 같은 폴더에 있어야 실행 시 dll을 찾는다
	targetdir ("Binaries/%{cfg.buildcfg}")
	objdir    ("Intermediate/%{cfg.buildcfg}/%{prj.name}")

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
end

workspace "JEngine"
	architecture "x86_64"
	configurations { "Debug", "Release" }
	startproject "JEngineEditor"
	location "."

-- 엔진: 런타임 모듈 전체를 하나의 DLL로 만든다
project "JEngine"
	location (EngineDir)
	kind "SharedLib"
	CommonSettings()

	files
	{
		-- 폴더를 새로 만들어도 다시 생성하면 자동 포함
		SourceDir .. "/**.h",
		SourceDir .. "/**.cpp",
	}

	EnginePublicIncludes()
	defines (ModuleApiDefines("__declspec(dllexport)"))

	-- UE의 PublicSystemLibraries에 대응
	links { "d3d11", "dxgi", "d3dcompiler" }

-- 에디터: 진입점(main)을 가진 실행 파일. 엔진 DLL을 링크한다.
project "JEngineEditor"
	location (EditorDir)
	kind "ConsoleApp"
	CommonSettings()

	files
	{
		EditorDir .. "/Source/**.h",
		EditorDir .. "/Source/**.cpp",

		-- ImGui는 에디터 UI 전용이라 에디터에서만 컴파일한다.
		-- 엔진 DLL에도 넣으면 ImGui 전역 컨텍스트(GImGui)가 DLL과 exe에 하나씩 생긴다.
		ThirdParty .. "/imgui/*.h",
		ThirdParty .. "/imgui/*.cpp",
		ThirdParty .. "/imgui/backends/imgui_impl_win32.*",
		ThirdParty .. "/imgui/backends/imgui_impl_dx11.*",
	}

	-- 프로젝트 폴더 밖의 ImGui 파일도 ThirdParty 필터 아래에 보이게 한다
	vpaths
	{
		["ThirdParty/imgui/*"] = ThirdParty .. "/imgui/**",
	}

	EnginePublicIncludes()
	includedirs
	{
		EditorDir .. "/Source",
		ThirdParty .. "/imgui",
		ThirdParty .. "/imgui/backends",
	}
	defines (ModuleApiDefines("__declspec(dllimport)"))

	-- JEngine: 엔진 DLL의 임포트 라이브러리(JEngine.lib)를 링크하고 빌드 순서도 맞춘다
	-- d3d11, d3dcompiler: ImGui DX11 백엔드가 직접 호출한다
	links { "JEngine", "d3d11", "d3dcompiler" }
