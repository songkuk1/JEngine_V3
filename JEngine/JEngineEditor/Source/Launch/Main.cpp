#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include "LaunchEngineLoop.h"
#include "Editor/EditorEngine.h" 


namespace
{
	const wchar_t* WindowClassName = L"JEngineEditorWindow";
	const wchar_t* WindowTitle     = L"JEngine Editor";

	bool bRequestExit = false;

	// 창에 들어오는 메시지(닫기, 크기 변경, 입력 등)를 처리한다
	LRESULT CALLBACK EditorWndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
	{
		switch (Msg)
		{
		case WM_DESTROY:
			// 창이 파괴되면 메시지 루프에 WM_QUIT을 보낸다
			PostQuitMessage(0);
			return 0;
		}

		return DefWindowProcW(hWnd, Msg, wParam, lParam);
	}

	HWND CreateEditorWindow(HINSTANCE hInstance, int ClientWidth, int ClientHeight)
	{
		WNDCLASSEXW WindowClass = {};
		WindowClass.cbSize        = sizeof(WNDCLASSEXW);
		WindowClass.style         = CS_HREDRAW | CS_VREDRAW;
		WindowClass.lpfnWndProc   = EditorWndProc;
		WindowClass.hInstance     = hInstance;
		WindowClass.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
		WindowClass.lpszClassName = WindowClassName;

		if (!RegisterClassExW(&WindowClass))
		{
			return nullptr;
		}

		// 요청한 크기는 그리기 영역(클라이언트) 기준이다. 제목 표시줄과 테두리만큼 창 크기를 늘린다.
		const DWORD Style = WS_OVERLAPPEDWINDOW;
		RECT Rect = { 0, 0, ClientWidth, ClientHeight };
		AdjustWindowRect(&Rect, Style, FALSE);

		return CreateWindowExW(
			0,
			WindowClassName,
			WindowTitle,
			Style,
			CW_USEDEFAULT, CW_USEDEFAULT,
			Rect.right - Rect.left, Rect.bottom - Rect.top,
			nullptr, nullptr, hInstance, nullptr);
	}
}

int main()
{
	HINSTANCE hInstance = GetModuleHandleW(nullptr);
	HWND hWnd = CreateEditorWindow(hInstance, 1280, 720);



	FEngineLoop GEnigne;
	//지금은 에디터 엔진으로 고정, 나중에 게임 엔진 버전으로 갈라지게 만들어야함
	GEnigne.Init(new UEditorEngine(hWnd, 1280, 720));


	

	
	if (hWnd == nullptr)
	{
		MessageBoxW(nullptr, L"창 생성 실패", WindowTitle, MB_OK | MB_ICONERROR);
		return 1;
	}

	ShowWindow(hWnd, SW_SHOW);
	UpdateWindow(hWnd);

	// 메인 루프: 쌓인 메시지를 모두 처리한 뒤 한 프레임을 진행한다.
	// GetMessage는 메시지가 올 때까지 멈추므로, 매 프레임 그려야 하는 엔진은 PeekMessage를 쓴다.
	while (!bRequestExit)
	{
		MSG Msg = {};
		while (PeekMessageW(&Msg, nullptr, 0, 0, PM_REMOVE))
		{
			if (Msg.message == WM_QUIT)
			{
				bRequestExit = true;
				break;
			}

			TranslateMessage(&Msg);
			DispatchMessageW(&Msg);
		}

		if (bRequestExit)
		{
			break;
		}

		// TODO: 여기서 엔진 Tick과 렌더링을 수행한다

		GEnigne.mainLoop();


	}

	GEnigne.Exit();

	UnregisterClassW(WindowClassName, hInstance);
	return 0;
}
