#include <windows.h>
#include <audiopolicy.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <wrl/client.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>

using Microsoft::WRL::ComPtr;

static float sample(IMMDeviceEnumerator* devices, DWORD pid, bool& found)
{
    ComPtr<IMMDeviceCollection> outputs;
    if (FAILED(devices->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &outputs))) return 0;
    UINT count = 0;
    outputs->GetCount(&count);
    float peak = 0;
    for (UINT i = 0; i < count; ++i) {
        ComPtr<IMMDevice> output;
        ComPtr<IAudioSessionManager2> manager;
        ComPtr<IAudioSessionEnumerator> sessions;
        if (FAILED(outputs->Item(i, &output)) ||
            FAILED(output->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, &manager)) ||
            FAILED(manager->GetSessionEnumerator(&sessions))) continue;
        int sessionCount = 0;
        sessions->GetCount(&sessionCount);
        for (int j = 0; j < sessionCount; ++j) {
            ComPtr<IAudioSessionControl> control;
            ComPtr<IAudioSessionControl2> process;
            ComPtr<IAudioMeterInformation> meter;
            DWORD sessionPid = 0;
            if (FAILED(sessions->GetSession(j, &control)) || FAILED(control.As(&process)) ||
                process->GetProcessId(&sessionPid) != S_OK || sessionPid != pid ||
                FAILED(control.As(&meter))) continue;
            float value = 0;
            if (SUCCEEDED(meter->GetPeakValue(&value))) {
                found = true;
                peak = std::max(peak, value);
            }
        }
    }
    return peak;
}

int main(int argc, char** argv)
{
    if (argc != 2) return 2;
    const DWORD pid = std::strtoul(argv[1], nullptr, 10);
    if (!pid) return 2;
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return 3;
    ComPtr<IMMDeviceEnumerator> devices;
    const HRESULT status = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&devices));
    bool found = false;
    float peak = 0;
    if (SUCCEEDED(status)) {
        for (unsigned i = 0; i < 15; ++i) {
            peak = std::max(peak, sample(devices.Get(), pid, found));
            if (peak > 0.001f) break;
            Sleep(100);
        }
        devices.Reset();
    }
    CoUninitialize();
    std::printf("pid=%lu session=%d peak=%.6f\n", pid, found, peak);
    return FAILED(status) ? 3 : peak > 0.001f ? 0 : 1;
}
