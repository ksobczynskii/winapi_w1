#include "app_2048.h"
#include <stdexcept>
std::wstring const app_2048::s_class_name{L"2048 Window"};

bool app_2048::register_class()
{														  // dokumentacja winapi kaze nam zarejestrowac klase okienka odpowiednimi parametrami przed utworzeniem okienka
	WNDCLASSEXW desc{};									  // struktura opisujaca paramsy okna
	if (GetClassInfoExW(m_instance, s_class_name.c_str(), // funkcja zwraca 0 jak nie jest zarejestrowana, zapobieganie ponownej rejestracji
						&desc) != 0)
		return true;
	desc = {.cbSize = sizeof(WNDCLASSEXW),				   // rozmiar struktury, wymaganie winapi
			.lpfnWndProc = window_proc_static,			   // wskaznik do funkcji obslugujacej zdarzenia
			.hInstance = m_instance,					   // uchwyt do aplikacji
			.hCursor = LoadCursorW(nullptr, L"IDC_ARROW"), // typ kursora
			.lpszClassName = s_class_name.c_str()};		   // tworzymy strukture opisujaca klase do rejestracji klasy
	return RegisterClassExW(&desc) != 0;				   // zwracamy sukces w przypadku zarejestrowania klasy
}

HWND app_2048::create_window() // tu tworzymy okienko  po wstepnym zarejestrowaniu
{
	return CreateWindowExW(			 // funkcja CreateWindowExW zwraca handler do window
		0 /*empty extended styles*/, // nie dodajemy zadnych stylow
		s_class_name.c_str(),		 // nazwe klasy przekazujemy, teraz okno wie jaka metode wywolac po kliknieciu/ innej akcji
		L"2048",					 // co wyswietli sie na pasku okienka
		WS_OVERLAPPED | WS_SYSMENU | WS_CAPTION |
			WS_BORDER | WS_MINIMIZEBOX, // flagi m.in CAPTION - ma pasek tytulu, WS_SYSMENU - menu systemowe (zamykanie etc.)
		// WS_MINIMIZEBOX - mozna minimalizowac, WS_SIZEBOX - mozna zmieniac rozmiar okna -- tu nie ma
		CW_USEDEFAULT, 0, /*default position*/
		CW_USEDEFAULT, 0, /*default size*/
		nullptr,		  // pointer do parent
		nullptr,		  // pointer do menu
		m_instance,		  // instancja aplikacji
		this);			  // przekazujemy instancje klasy aby moc potem wywolac funkcje niestatyczna
}
LRESULT app_2048::window_proc_static(
	HWND window,
	UINT message,
	WPARAM wparam,
	LPARAM lparam)
{
	app_2048 *app = nullptr;
	if (message == WM_NCCREATE) // komnuikat do aplikacji po powstaniu okienka
	{
		auto p = reinterpret_cast<LPCREATESTRUCTW>(lparam); // jak okienko jest tworzone to lparam zawiera pointer na struct
		app = static_cast<app_2048 *>(p->lpCreateParams);	// jednym z parametrow struktury jest pointer na instancje aplikacji
		SetWindowLongPtrW(window, GWLP_USERDATA,			// przypisuje okienku instancje klasy wyluskana (przecastowana na pointer)
						  reinterpret_cast<LONG_PTR>(app));
	}
	else
	{
		app = reinterpret_cast<app_2048 *>(
			GetWindowLongPtrW(window, GWLP_USERDATA)); // funkcja wyciaga instancje klasy
	}
	if (app != nullptr)
	{
		return app->window_proc(window, message,
								wparam, lparam); // przekazujemy wszystko i wywolujemy na metodzie niestatycznej - pelna dostepnosc do klasy
	}
	return DefWindowProcW(window, message, wparam, lparam); // default action handler
}

LRESULT app_2048::window_proc(
	HWND window, UINT message,
	WPARAM wparam, LPARAM lparam)
{
	switch (message)
	{						   // switch case na podstawie message ktory dostaniemy
	case WM_CLOSE:			   // przycisk x lub alt+f4
		DestroyWindow(window); // wysyla komunikat WM_DESTROY i zamyka okno ale nie program
		return 0;
	case WM_DESTROY:
		if (window == m_main)			   // czy zamkniete okno to nasze okno ?
			PostQuitMessage(EXIT_SUCCESS); // do kolejki dodajemy message exit - powoduje przerwanie petli while z run()
		return 0;
	}
	return DefWindowProcW(window, message, wparam, lparam); // defaultowa procedura windows
}

app_2048::app_2048(HINSTANCE instance) // konstruktor
	: m_instance{instance}, m_main{}
{
	register_class();		  // rejestrujemy klase
	m_main = create_window(); // tworzymy okienko
}

int app_2048::run(int show_command) // funkcja glowna
{
	ShowWindow(m_main, show_command);
	MSG msg{};
	BOOL result = TRUE;
	while ((result = GetMessageW(&msg, nullptr, 0, 0)) != 0) // pobieramy z kolejki komunikaty do msg i sprawdzamy rezultat.
	{
		if (result == -1)
			return EXIT_FAILURE;
		TranslateMessage(&msg); // translacja kombinacji klawiszowych
		DispatchMessageW(&msg); // wysyla procedure do funkcji obslugujacej
	}
	return EXIT_SUCCESS;
}

// WZORCE:

#include <windows.h>
#include <cwchar>

// Przykładowa procedura okna
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
	switch (msg)
	{
	case WM_MOUSEMOVE:
	{
		// WM_MOUSEMOVE - mysz poruszyła się nad obszarem klienta okna
		// W lparam są spakowane współrzędne x i y

		int x = (int)(short)LOWORD(lparam);
		int y = (int)(short)HIWORD(lparam);

		wchar_t buffer[128];
		swprintf_s(buffer, L"Ruch myszy: x=%d y=%d", x, y);

		// Zmieniamy tytuł okna na aktualną pozycję myszy
		SetWindowTextW(hwnd, buffer);

		return 0;
	}

	case WM_LBUTTONDOWN:
	{
		// Lewy przycisk myszy został wciśnięty

		int x = (int)(short)LOWORD(lparam);
		int y = (int)(short)HIWORD(lparam);

		wchar_t buffer[128];
		swprintf_s(buffer, L"LEFT DOWN: x=%d y=%d", x, y);
		SetWindowTextW(hwnd, buffer);

		// Jeśli chcesz śledzić mysz nawet po wyjściu poza okno podczas przeciągania:
		// SetCapture(hwnd);

		return 0;
	}

	case WM_LBUTTONUP:
	{
		// Lewy przycisk myszy został puszczony

		int x = (int)(short)LOWORD(lparam);
		int y = (int)(short)HIWORD(lparam);

		wchar_t buffer[128];
		swprintf_s(buffer, L"LEFT UP: x=%d y=%d", x, y);
		SetWindowTextW(hwnd, buffer);

		// Jeśli wcześniej było SetCapture(hwnd), to tu zwykle:
		// ReleaseCapture();

		return 0;
	}

	case WM_RBUTTONDOWN:
	{
		// Prawy przycisk myszy został wciśnięty

		int x = (int)(short)LOWORD(lparam);
		int y = (int)(short)HIWORD(lparam);

		wchar_t buffer[128];
		swprintf_s(buffer, L"RIGHT DOWN: x=%d y=%d", x, y);
		SetWindowTextW(hwnd, buffer);

		return 0;
	}

	case WM_RBUTTONUP:
	{
		// Prawy przycisk myszy został puszczony

		int x = (int)(short)LOWORD(lparam);
		int y = (int)(short)HIWORD(lparam);

		wchar_t buffer[128];
		swprintf_s(buffer, L"RIGHT UP: x=%d y=%d", x, y);
		SetWindowTextW(hwnd, buffer);

		return 0;
	}

	case WM_MBUTTONDOWN:
	{
		// Środkowy przycisk myszy został wciśnięty

		SetWindowTextW(hwnd, L"Middle mouse button down");
		return 0;
	}

	case WM_MOUSEWHEEL:
	{
		// Obrót kółkiem myszy
		// Dodatnia wartość -> zwykle scroll w górę
		// Ujemna wartość -> zwykle scroll w dół

		short delta = (short)HIWORD(wparam);

		wchar_t buffer[128];
		swprintf_s(buffer, L"Mouse wheel delta = %d", delta);
		SetWindowTextW(hwnd, buffer);

		return 0;
	}

	case WM_KEYDOWN:
	{
		// Klawisz został wciśnięty
		// wparam zawiera kod klawisza

		if (wparam == VK_ESCAPE)
		{
			SetWindowTextW(hwnd, L"ESC pressed");
			DestroyWindow(hwnd); // zamknij okno
			return 0;
		}

		if (wparam == VK_LEFT)
		{
			SetWindowTextW(hwnd, L"LEFT ARROW pressed");
			return 0;
		}

		if (wparam == VK_RIGHT)
		{
			SetWindowTextW(hwnd, L"RIGHT ARROW pressed");
			return 0;
		}

		if (wparam == VK_UP)
		{
			SetWindowTextW(hwnd, L"UP ARROW pressed");
			return 0;
		}

		if (wparam == VK_DOWN)
		{
			SetWindowTextW(hwnd, L"DOWN ARROW pressed");
			return 0;
		}

		if (wparam == 'W')
		{
			SetWindowTextW(hwnd, L"W pressed");
			return 0;
		}

		if (wparam == 'A')
		{
			SetWindowTextW(hwnd, L"A pressed");
			return 0;
		}

		if (wparam == 'S')
		{
			SetWindowTextW(hwnd, L"S pressed");
			return 0;
		}

		if (wparam == 'D')
		{
			SetWindowTextW(hwnd, L"D pressed");
			return 0;
		}

		return 0;
	}

	case WM_KEYUP:
	{
		// Klawisz został puszczony

		SetWindowTextW(hwnd, L"Key released");
		return 0;
	}

	case WM_CHAR:
	{
		// WM_CHAR służy bardziej do wpisywania znaków tekstowych
		// np. liter do pola tekstowego
		// wparam zawiera znak Unicode

		wchar_t ch = (wchar_t)wparam;
		wchar_t buffer[128];
		swprintf_s(buffer, L"Character typed: %c", ch);
		SetWindowTextW(hwnd, buffer);

		return 0;
	}

	case WM_COMMAND:
	{
		// WM_COMMAND przychodzi np. z:
		// - menu
		// - buttonów
		// - akceleratorów klawiaturowych

		int id = LOWORD(wparam);

		switch (id)
		{
		case 1:
			// przykładowe ID przycisku albo pozycji menu
			SetWindowTextW(hwnd, L"Command 1 clicked");
			return 0;

		case 2:
			SetWindowTextW(hwnd, L"Command 2 clicked");
			return 0;
		}

		return 0;
	}

	case WM_PAINT:
	{
		// Tu rysujemy zawartość okna
		// To jedyne poprawne miejsce na zwykłe rysowanie GDI

		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hwnd, &ps);

		// Prosty napis
		TextOutW(hdc, 20, 20, L"Hello from WM_PAINT", 19);

		// Przykładowy prostokąt
		Rectangle(hdc, 20, 60, 200, 140);

		EndPaint(hwnd, &ps);
		return 0;
	}

	case WM_SIZE:
	{
		// Rozmiar okna się zmienił
		// LOWORD(lparam) = nowa szerokość
		// HIWORD(lparam) = nowa wysokość

		int width = LOWORD(lparam);
		int height = HIWORD(lparam);

		wchar_t buffer[128];
		swprintf_s(buffer, L"Resize: width=%d height=%d", width, height);
		SetWindowTextW(hwnd, buffer);

		return 0;
	}

	case WM_CLOSE:
		// Użytkownik kliknął X w oknie
		DestroyWindow(hwnd);
		return 0;

	case WM_DESTROY:
		// Okno jest niszczone - kończymy pętlę komunikatów
		PostQuitMessage(0);
		return 0;
	}

	// Jeśli nie obsługujemy komunikatu sami,
	// przekazujemy go do domyślnej obsługi Windowsa
	return DefWindowProcW(hwnd, msg, wparam, lparam);
}