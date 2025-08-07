#include <windows.h>
#include <iostream>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <comdef.h>

HHOOK g_hMouseHook = NULL;
IAudioEndpointVolume* g_pEndpointVolume = NULL;
int g_screenWidth = 0;
int g_screenHeight = 0;
const int CORNER_SIZE = 100; // scroll field

bool InitializeAudio() {
    HRESULT hr = CoInitialize(NULL);
    if (FAILED(hr)) return false;
    IMMDeviceEnumerator* pEnumerator = NULL;
    hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), NULL, CLSCTX_ALL,
        __uuidof(IMMDeviceEnumerator), (void**)&pEnumerator);
    if (FAILED(hr)) return false;
    IMMDevice* pDevice = NULL;
    hr = pEnumerator->GetDefaultAudioEndpoint(eRender, eConsole, &pDevice);
    pEnumerator->Release();
    if (FAILED(hr)) return false;
    hr = pDevice->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
        NULL, (void**)&g_pEndpointVolume);
    pDevice->Release();

    return SUCCEEDED(hr);
}

float GetCurrentVolume() {
    if (!g_pEndpointVolume) return 0.0f;

    float volume = 0.0f;
    g_pEndpointVolume->GetMasterVolumeLevelScalar(&volume);
    return volume;
}

void SetVolume(float volume) {
    if (!g_pEndpointVolume) return;
    if (volume < 0.0f) volume = 0.0f;
    if (volume > 1.0f) volume = 1.0f;
    g_pEndpointVolume->SetMasterVolumeLevelScalar(volume, NULL);
}

// buttons emulation
void ShowVolumeOSD(bool volumeUp) {
    INPUT input = { 0 };
    input.type = INPUT_KEYBOARD;
    input.ki.dwFlags = 0;
    if (volumeUp) {input.ki.wVk = VK_VOLUME_UP;}
    else {input.ki.wVk = VK_VOLUME_DOWN;}
    SendInput(1, &input, sizeof(INPUT));
    input.ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(1, &input, sizeof(INPUT));
}

bool IsInTopRightCorner(POINT pt) {
    return (pt.x >= g_screenWidth - CORNER_SIZE && pt.y <= CORNER_SIZE);
}

LRESULT CALLBACK MouseHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode >= 0) {
        if (wParam == WM_MOUSEWHEEL) {
            POINT pt;
            GetCursorPos(&pt);
            if (IsInTopRightCorner(pt)) {
                MSLLHOOKSTRUCT* pMouseStruct = (MSLLHOOKSTRUCT*)lParam;
                short wheelDelta = GET_WHEEL_DELTA_WPARAM(pMouseStruct->mouseData);
                float currentVolume = GetCurrentVolume();
                float volumeStep = 0.05f;
                bool volumeUp = false;
                if (wheelDelta > 0) {
                    currentVolume += volumeStep;
                    volumeUp = true;
                }
                else {
                    currentVolume -= volumeStep;
                    volumeUp = false;
                }
                SetVolume(currentVolume);
                ShowVolumeOSD(volumeUp);
                std::cout << "Volume: " << (int)(currentVolume * 100) << "%" << std::endl;
                return 1;
            }
        }
    }
    return CallNextHookEx(g_hMouseHook, nCode, wParam, lParam);
}

bool InstallMouseHook() {
    g_hMouseHook = SetWindowsHookEx(WH_MOUSE_LL, MouseHookProc,
        GetModuleHandle(NULL), 0);
    return (g_hMouseHook != NULL);
}

void UninstallMouseHook() {
    if (g_hMouseHook) {
        UnhookWindowsHookEx(g_hMouseHook);
        g_hMouseHook = NULL;
    }
}

void Cleanup() {
    UninstallMouseHook();
    if (g_pEndpointVolume) {
        g_pEndpointVolume->Release();
        g_pEndpointVolume = NULL;
    }
    CoUninitialize();
}

int main() {
    g_screenWidth = GetSystemMetrics(SM_CXSCREEN);
    g_screenHeight = GetSystemMetrics(SM_CYSCREEN);
    std::cout << "Screen resolution: " << g_screenWidth << "x" << g_screenHeight << std::endl;
    std::cout << "Active corner size: " << CORNER_SIZE << " pixels" << std::endl;
    if (!InitializeAudio()) {
        std::cerr << "Failed to initialize audio system!" << std::endl;
        return 1;
    }
    std::cout << "Audio system initialized." << std::endl;
    if (!InstallMouseHook()) {
        std::cerr << "Failed to install mouse hook!" << std::endl;
        Cleanup();
        return 1;
    }
    std::cout << "Mouse hook installed successfully." << std::endl;
    std::cout << "Move cursor to top-right corner (" << CORNER_SIZE << "x" << CORNER_SIZE << " pixels) and use mouse wheel to control volume." << std::endl;
    std::cout << "Press Ctrl+C to exit..." << std::endl;

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    Cleanup();
    return 0;
}