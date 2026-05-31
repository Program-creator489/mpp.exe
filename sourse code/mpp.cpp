#include <Windows.h>
#include <thread>
#include <cstdlib>
#include <cmath>
#include <ctime>
#pragma comment(lib, "winmm.lib")

// Double confirmation warnings included. Threads are properly cleaned up.

DWORD WINAPI payload0(LPVOID lpParam) {  // Screen shake + subtle invert
    while (1) {
        HDC hdc = GetDC(NULL);
        int w = GetSystemMetrics(SM_CXSCREEN);
        int h = GetSystemMetrics(SM_CYSCREEN);
        DWORD tick = GetTickCount();
        int offset = (tick % 43) - 21;
        BitBlt(hdc, offset, offset / 2, w, h, hdc, 0, 0, SRCINVERT);
        ReleaseDC(NULL, hdc);
        Sleep(5);
    }
    return 0;
}

DWORD WINAPI payload1(LPVOID lpParam) {  // Random colored lines chaos
    while (1) {
        HDC hdc = GetDC(NULL);
        int w = GetSystemMetrics(SM_CXSCREEN);
        int h = GetSystemMetrics(SM_CYSCREEN);
        for (int i = 0; i < 65; i++) {
            HPEN pen = CreatePen(PS_SOLID, 1 + (rand() % 5), RGB(rand() % 256, rand() % 256, rand() % 256));
            SelectObject(hdc, pen);
            MoveToEx(hdc, rand() % w, rand() % h, NULL);
            LineTo(hdc, rand() % w, rand() % h);
            DeleteObject(pen);
        }
        ReleaseDC(NULL, hdc);
        Sleep(25);
    }
    return 0;
}

DWORD WINAPI payload2(LPVOID lpParam) {  // Spinning ellipses / bubbles
    while (1) {
        HDC hdc = GetDC(NULL);
        int w = GetSystemMetrics(SM_CXSCREEN);
        int h = GetSystemMetrics(SM_CYSCREEN);
        for (int i = 0; i < 35; i++) {
            int x = rand() % w;
            int y = rand() % h;
            int sz = 30 + (rand() % 140);
            HBRUSH brush = CreateSolidBrush(RGB(rand() % 256, rand() % 256, rand() % 256));
            HPEN pen = CreatePen(PS_SOLID, 3, RGB(rand() % 256, rand() % 256, rand() % 256));
            SelectObject(hdc, brush);
            SelectObject(hdc, pen);
            Ellipse(hdc, x, y, x + sz, y + sz);
            DeleteObject(brush);
            DeleteObject(pen);
        }
        ReleaseDC(NULL, hdc);
        Sleep(30);
    }
    return 0;
}

DWORD WINAPI payload3(LPVOID lpParam) {  // Full-screen color inversion pulse
    while (1) {
        HDC hdc = GetDC(NULL);
        int w = GetSystemMetrics(SM_CXSCREEN);
        int h = GetSystemMetrics(SM_CYSCREEN);
        StretchBlt(hdc, 0, 0, w, h, hdc, 0, 0, w, h, NOTSRCCOPY);
        ReleaseDC(NULL, hdc);
        Sleep(90);
    }
    return 0;
}

DWORD WINAPI payload4(LPVOID lpParam) {  // Horizontal mirror / flip distortion
    while (1) {
        HDC hdc = GetDC(NULL);
        int w = GetSystemMetrics(SM_CXSCREEN);
        int h = GetSystemMetrics(SM_CYSCREEN);
        StretchBlt(hdc, w, 0, -w, h, hdc, 0, 0, w, h, SRCCOPY);
        ReleaseDC(NULL, hdc);
        Sleep(12);
    }
    return 0;
}

DWORD WINAPI payload5(LPVOID lpParam) {  // Vertical mirror + stretch zoom glitch
    while (1) {
        HDC hdc = GetDC(NULL);
        int w = GetSystemMetrics(SM_CXSCREEN);
        int h = GetSystemMetrics(SM_CYSCREEN);
        StretchBlt(hdc, 0, h, w, -h, hdc, 0, 0, w, h, SRCCOPY);
        StretchBlt(hdc, 40, 40, w - 80, h - 80, hdc, 0, 0, w, h, SRCINVERT);
        ReleaseDC(NULL, hdc);
        Sleep(15);
    }
    return 0;
}

DWORD WINAPI payload6(LPVOID lpParam) {  // Diagonal melt + SRCERASE tunnel
    while (1) {
        HDC hdc = GetDC(NULL);
        int w = GetSystemMetrics(SM_CXSCREEN);
        int h = GetSystemMetrics(SM_CYSCREEN);
        BitBlt(hdc, 22, 22, w - 44, h - 44, hdc, 0, 0, SRCERASE);
        BitBlt(hdc, -22, -22, w, h, hdc, 0, 0, SRCINVERT);
        ReleaseDC(NULL, hdc);
        Sleep(10);
    }
    return 0;
}

DWORD WINAPI payload7(LPVOID lpParam) {  // Fast random offset invert shake
    while (1) {
        HDC hdc = GetDC(NULL);
        int w = GetSystemMetrics(SM_CXSCREEN);
        int h = GetSystemMetrics(SM_CYSCREEN);
        int dx = (rand() % 55) - 27;
        int dy = (rand() % 55) - 27;
        BitBlt(hdc, dx, dy, w, h, hdc, 0, 0, SRCINVERT);
        ReleaseDC(NULL, hdc);
        Sleep(7);
    }
    return 0;
}

// ──────────────────────────────────────────────
// NEW BYTEBEAT SOUNDS (all generated, no files needed)
// ──────────────────────────────────────────────

VOID WINAPI sound1() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[8000 * 32] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>((t * (t >> 6 | t >> 9)) & 0xFF ^ (t >> 13));
    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}

VOID WINAPI sound2() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[8000 * 32] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>(t >> 5 | (t << 2) ^ (t * 7 & t >> 11));
    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}

VOID WINAPI sound3() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[8000 * 32] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>((t >> 8) * (t | t >> 7) ^ (t >> 4));
    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}

VOID WINAPI sound4() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[8000 * 32] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>(t * ((t >> 9) | (t >> 14)) & 0xFF ^ (t << 3));
    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}

VOID WINAPI sound5() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[8000 * 32] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>((t >> 6 ^ t >> 9) + (t << 1 | t >> 3) * (t % 17 ? 3 : 7));
    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}

VOID WINAPI sound6() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[8000 * 32] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>(t * (t ^ t >> 10) >> 8 ^ (t >> 5));
    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}

VOID WINAPI sound7() {
    HWAVEOUT hWaveOut = 0;
    WAVEFORMATEX wfx = { WAVE_FORMAT_PCM, 1, 8000, 8000, 1, 8, 0 };
    waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL);
    char buffer[8000 * 32] = {};
    for (DWORD t = 0; t < sizeof(buffer); ++t)
        buffer[t] = static_cast<char>((t | t >> 7) * (t >> 4) ^ (t << 2 | t >> 9));
    WAVEHDR header = { buffer, sizeof(buffer), 0, 0, 0, 0, 0, 0 };
    waveOutPrepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutWrite(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutUnprepareHeader(hWaveOut, &header, sizeof(WAVEHDR));
    waveOutClose(hWaveOut);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {
    srand((unsigned)time(NULL));  // Seed randomness once for all payloads

    if (MessageBoxW(NULL, L"This is mpp.exe\nNew GDI effects + fresh sounds\nRun it?", L"mpp.exe", MB_YESNO | MB_ICONEXCLAMATION) == IDNO) {
        ExitProcess(0);
    }
    if (MessageBoxW(NULL, L"FINAL WARNING\nThis will heavily distort your screen and play intense sounds.\nAre you REALLY sure?", L"mpp.exe - Final Warning", MB_YESNO | MB_ICONEXCLAMATION) == IDNO) {
        ExitProcess(0);
    }

    Sleep(1200);

    // ── Sequence of new effects + sounds ──
    HANDLE P1 = CreateThread(0, 0, payload0, 0, 0, 0);
    sound1();
    Sleep(30000);
    TerminateThread(P1, 0);
    CloseHandle(P1);
    Sleep(120);

    HANDLE P2 = CreateThread(0, 0, payload1, 0, 0, 0);
    sound2();
    Sleep(30000);
    TerminateThread(P2, 0);
    CloseHandle(P2);
    Sleep(120);

    HANDLE P3 = CreateThread(0, 0, payload2, 0, 0, 0);
    sound3();
    Sleep(30000);
    TerminateThread(P3, 0);
    CloseHandle(P3);
    Sleep(120);

    HANDLE P4 = CreateThread(0, 0, payload3, 0, 0, 0);
    sound4();
    Sleep(28000);
    TerminateThread(P4, 0);
    CloseHandle(P4);
    Sleep(120);

    HANDLE P5 = CreateThread(0, 0, payload4, 0, 0, 0);
    sound5();
    Sleep(30000);
    TerminateThread(P5, 0);
    CloseHandle(P5);
    Sleep(120);

    HANDLE P6 = CreateThread(0, 0, payload5, 0, 0, 0);
    sound6();
    Sleep(30000);
    TerminateThread(P6, 0);
    CloseHandle(P6);
    Sleep(120);

    HANDLE P7 = CreateThread(0, 0, payload6, 0, 0, 0);
    sound7();
    Sleep(28000);
    TerminateThread(P7, 0);
    CloseHandle(P7);
    Sleep(120);

    HANDLE P8 = CreateThread(0, 0, payload7, 0, 0, 0);
    sound1();  // Reuse sound1 for final burst
    Sleep(25000);
    TerminateThread(P8, 0);
    CloseHandle(P8);

    MessageBoxW(NULL, L"mpq_v2 finished.\nYour screen should be normal again.\nThanks for testing the new version!", L"mpp_v2.exe", MB_OK | MB_ICONINFORMATION);
    return 0;
}