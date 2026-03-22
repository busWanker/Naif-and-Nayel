#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <mmsystem.h>
#include <cmath>
#include <string.h>
#pragma comment(lib, "winmm.lib")

// ===== BYTEBEAT =====
void PlayBytebeat(int formulaID, int durationSec)
{
    const int sampleRate = 8000;
    int samples = sampleRate * durationSec;
    char* buffer = new char[samples];

    for (int t = 0; t < samples; t++)
    {
        switch (formulaID)
        {
        case 1: buffer[t] = (char)((t * (t >> 5 | t >> 8)) >> (t >> 16)); break;
        case 2: buffer[t] = (char)((t * ((t >> 11) & (t >> 8))) & 123); break;
        case 3: buffer[t] = (char)(t * (42 & (t >> 10))); break;
        case 4: buffer[t] = (char)((t >> 4) | (t * (t >> 5))); break;
        case 5: buffer[t] = (char)((t * (t >> 3 | t >> 8)) >> (t >> 12)); break;
        case 6: buffer[t] = (char)((t * (((t >> 7) | (t >> 6)) & 63)) & 255); break;
        case 7: buffer[t] = (char)((t * (t >> 6 | t >> 9)) >> (t >> 14)); break;
        case 8: buffer[t] = (char)((t * (((t >> 5) ^ (t >> 8))) >> (t >> 11))); break;
        case 9: buffer[t] = (char)((t * (t >> 4 | t >> 7)) & (t >> 10)); break;
        }
    }

    WAVEFORMATEX wf = { WAVE_FORMAT_PCM, 1, sampleRate, sampleRate, 1, 8, 0 };
    HWAVEOUT hWave;
    waveOutOpen(&hWave, WAVE_MAPPER, &wf, 0, 0, CALLBACK_NULL);

    WAVEHDR header = {};
    header.lpData = buffer;
    header.dwBufferLength = samples;

    waveOutPrepareHeader(hWave, &header, sizeof(header));
    waveOutWrite(hWave, &header, sizeof(header));

    Sleep(durationSec * 1000);

    waveOutUnprepareHeader(hWave, &header, sizeof(header));
    waveOutClose(hWave);
    delete[] buffer;
}

// ===== STAGES 1–8 =====
void StageVisual(int effect)
{
    HDC hdc = GetDC(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    DWORD start = GetTickCount();

    while (GetTickCount() - start < 30000)
    {
        switch (effect)
        {
        case 1: BitBlt(hdc, 0, 0, w, h, hdc, 0, 0, NOTSRCCOPY); break;
        case 2: StretchBlt(hdc, rand() % w, rand() % h, 200, 200,
            hdc, rand() % w, rand() % h, 200, 200, SRCCOPY); break;
        case 3: BitBlt(hdc, rand() % 20 - 10, rand() % 20 - 10, w, h, hdc, 0, 0, SRCCOPY); break;
        case 4: {
            HBRUSH b = CreateSolidBrush(RGB(rand() % 256, rand() % 256, rand() % 256));
            HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, b);
            PatBlt(hdc, rand() % w, rand() % h, 200, 200, PATCOPY);
            SelectObject(hdc, oldBrush);
            DeleteObject(b);
        } break;
        case 5:
            BitBlt(hdc, 5, 0, w, h, hdc, 0, 0, SRCAND);
            BitBlt(hdc, -5, 0, w, h, hdc, 0, 0, SRCPAINT);
            break;
        case 6: StretchBlt(hdc, -10, -10, w + 20, h + 20, hdc, 0, 0, w, h, SRCCOPY); break;
        case 7: PatBlt(hdc, 0, 0, w, h, PATINVERT); break;
        case 8:
            for (int x = 0; x < w; x += 100)
                for (int y = 0; y < h; y += 100)
                    StretchBlt(hdc, x, y, 100, 100, hdc, 0, 0, w, h, SRCCOPY);
            break;
        }
        Sleep(10);
    }

    ReleaseDC(NULL, hdc);
}

// ===== FINAL STAGE =====
void FinalStage()
{
    HDC hdc = GetDC(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    POINT p;
    int hue = 0;
    DWORD start = GetTickCount();

    while (GetTickCount() - start < 30000)
    {
        BitBlt(hdc, rand() % w, rand() % h, w, h, hdc, rand() % 50 - 25, rand() % 50 - 25, NOTSRCCOPY);
        PatBlt(hdc, rand() % w, rand() % h, 200, 200, PATINVERT);

        GetCursorPos(&p);
        SetCursorPos(p.x + (rand() % 40 - 20), p.y + (rand() % 40 - 20));

        COLORREF c = RGB(
            (int)(sin(hue * 0.1) * 127 + 128),
            (int)(sin(hue * 0.2) * 127 + 128),
            (int)(sin(hue * 0.3) * 127 + 128)
        );

        SetTextColor(hdc, c);
        SetBkMode(hdc, TRANSPARENT);

        wchar_t text[] = L"Naif.exe";
        TextOutW(hdc, p.x + 10, p.y + 10, text, (int)wcslen(text));

        hue++;
        Sleep(10);
    }

    ReleaseDC(NULL, hdc);
}

// ===== WINAPI THREAD WRAPPER =====
DWORD WINAPI PlayBytebeatThread(LPVOID param)
{
    int* args = (int*)param;
    int formulaID = args[0];
    int durationSec = args[1];
    PlayBytebeat(formulaID, durationSec);
    delete[] args;
    return 0;
}

// ===== MAIN =====
int main()
{
    srand((unsigned int)time(0));

    // ⚠️ WARNINGS
    if (MessageBoxW(NULL,
        L"WARNING: This program contains flashing lights and intense visual effects.\nNot safe for photosensitive epilepsy.",
        L"Naif.exe",
        MB_OKCANCEL | MB_ICONWARNING) != IDOK) return 0;

    if (MessageBoxW(NULL,
        L"Final Warning: it will kill MBR.",
        L"Naif.exe made by Crick",
        MB_OKCANCEL | MB_ICONWARNING) != IDOK) return 0;

    // STAGES 1–8
    for (int stage = 1; stage <= 8; stage++)
    {
        int* args = new int[2] { stage, 30 };
        HANDLE hThread = CreateThread(NULL, 0, PlayBytebeatThread, args, 0, NULL);
        StageVisual(stage);
        WaitForSingleObject(hThread, INFINITE);
        CloseHandle(hThread);
    }

    // FINAL STAGE
    int* argsFinal = new int[2] { 9, 30 };
    HANDLE hThreadFinal = CreateThread(NULL, 0, PlayBytebeatThread, argsFinal, 0, NULL);
    FinalStage();
    WaitForSingleObject(hThreadFinal, INFINITE);
    CloseHandle(hThreadFinal);

    return 0;
}
