#include <windhawk_utils.h>

// O Windhawk inclui windows.h antes do mod, o que gera um aviso inofensivo aqui.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-W#warnings"
#include <winsock2.h>
#pragma clang diagnostic pop
#include <ws2ipdef.h>

#include <windows.h>
#include <windowsx.h>

#include <appmodel.h>
#include <audiopolicy.h>
#include <bluetoothapis.h>
#include <cfgmgr32.h>
#include <commctrl.h>
#include <d2d1_3.h>
#include <d3d11.h>
#include <dispatcherqueue.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <dxgi1_3.h>
#include <endpointvolume.h>
#include <exdisp.h>
#include <iphlpapi.h>
#include <mmdeviceapi.h>
#include <dbt.h>
#include <netlistmgr.h>
#include <powrprof.h>
#include <propsys.h>
#include <propvarutil.h>
#include <shellapi.h>
#include <shldisp.h>
#include <shlguid.h>
#include <shlobj.h>
#include <sddl.h>
#include <shcore.h>
#include <shellscalingapi.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <structuredquerycondition.h>
#include <tlogstg.h>
#include <uiautomation.h>
#include <uxtheme.h>
#include <wbemidl.h>
#include <wincodec.h>
#include <windows.ui.composition.interop.h>
#include <winioctl.h>
#include <wlanapi.h>
#include <wtsapi32.h>
#ifdef _WIN64
#include <ocidl.h>
#include <xamlom.h>
#endif
#undef GetCurrentTime  // colide com um método dos cabeçalhos do XAML

#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.ApplicationModel.DataTransfer.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Data.Pdf.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Geolocation.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.UI.Notifications.h>
#include <winrt/Windows.UI.Notifications.Management.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.h>
#ifdef _WIN64
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#endif

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <thread>
#include <vector>

namespace wuc = winrt::Windows::UI::Composition;
namespace wucd = winrt::Windows::UI::Composition::Desktop;
using winrt::com_ptr;
using Rect = D2D1_RECT_F;

// As duas interfaces abaixo não existem nos headers do mingw-w64.
struct ICompDesktopInterop : IUnknown {
    virtual HRESULT __stdcall CreateDesktopWindowTarget(HWND, BOOL, void**) = 0;
    virtual HRESULT __stdcall EnsureOnThread(DWORD) = 0;
};
__CRT_UUID_DECL(ICompDesktopInterop, 0x29E691FA, 0x4567, 0x4DCA, 0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07)

struct IShareInterop : IUnknown {  // IDataTransferManagerInterop
    virtual HRESULT __stdcall GetForWindow(HWND, REFIID, void**) = 0;
    virtual HRESULT __stdcall ShowShareUIForWindow(HWND) = 0;
};
__CRT_UUID_DECL(IShareInterop, 0x3A3DCD6C, 0x3EAB, 0x43DC, 0xBC, 0xDE, 0x45, 0x67, 0x1C, 0xE8, 0x00, 0xC8)

struct ICompSurfaceInterop : IUnknown {
    virtual HRESULT __stdcall BeginDraw(const RECT*, REFIID, void**, POINT*) = 0;
    virtual HRESULT __stdcall EndDraw() = 0;
    virtual HRESULT __stdcall Resize(SIZE) = 0;
    virtual HRESULT __stdcall Scroll(const RECT*, const RECT*, int, int) = 0;
    virtual HRESULT __stdcall ResumeDraw() = 0;
    virtual HRESULT __stdcall SuspendDraw() = 0;
};
__CRT_UUID_DECL(ICompSurfaceInterop, 0xFD04E6E3, 0xFE0C, 0x4C3C, 0xAB, 0x19, 0xA0, 0x76, 0x01, 0xA5, 0x76, 0xEE)

// Interfaces do Windows sem header público.
struct IRadioManager_ : IUnknown {
    virtual HRESULT __stdcall IsRMSupported(DWORD*) = 0;
    virtual HRESULT __stdcall GetUIRadioInstances(IUnknown**) = 0;
    virtual HRESULT __stdcall GetSystemRadioState(int* enabled, int*, int*) = 0;
    virtual HRESULT __stdcall SetSystemRadioState(int enabled) = 0;
};
__CRT_UUID_DECL(IRadioManager_, 0xDB3AFBFB, 0x08E6, 0x46C6, 0xAA, 0x70, 0xBF, 0x9A, 0x34, 0xC3, 0x0A, 0xB7)
static const CLSID kRadioManager = {0x581333F6, 0x28DB, 0x41BE, {0xBC, 0x7A, 0xFF, 0x20, 0x1F, 0x12, 0xF3, 0xF6}};

struct IQuietHours : IUnknown {
    virtual HRESULT __stdcall get_UserSelectedProfile(PWSTR*) = 0;
    virtual HRESULT __stdcall put_UserSelectedProfile(PCWSTR) = 0;
};
__CRT_UUID_DECL(IQuietHours, 0x6BFF4732, 0x81EC, 0x4FFB, 0xAE, 0x67, 0xB6, 0xC1, 0xBC, 0x29, 0x63, 0x1F)
static const CLSID kQuietHours = {0xF53321FA, 0x34F8, 0x4B7F, {0xB9, 0xA3, 0x36, 0x18, 0x77, 0xCB, 0x94, 0xCF}};

// Interpretador das buscas do Windows (structuredquery.h, ausente neste SDK).
struct IQuerySolution_ : IUnknown {
    virtual HRESULT WINAPI MakeNot() = 0;
    virtual HRESULT WINAPI MakeAndOr() = 0;
    virtual HRESULT WINAPI MakeLeaf() = 0;
    virtual HRESULT WINAPI Resolve(ICondition*, int, const SYSTEMTIME*, ICondition**) = 0;
    virtual HRESULT WINAPI GetQuery(ICondition**, IUnknown**) = 0;
};
struct IQueryParser_ : IUnknown {
    virtual HRESULT WINAPI Parse(PCWSTR, IEnumUnknown*, IQuerySolution_**) = 0;
};
struct IQueryParserManager_ : IUnknown {
    virtual HRESULT WINAPI CreateLoadedParser(PCWSTR, LANGID, REFIID, void**) = 0;
    virtual HRESULT WINAPI InitializeOptions(BOOL, BOOL, IQueryParser_*) = 0;
};
__CRT_UUID_DECL(IQueryParser_, 0x2EBDEE67, 0x3505, 0x43F8, 0x99, 0x46, 0xEA, 0x44, 0xAB, 0xC8, 0xE5, 0xB0)
__CRT_UUID_DECL(IQueryParserManager_, 0xA879E3C4, 0xAF77, 0x44FB, 0x8F, 0x37, 0xEB, 0xD1, 0x48, 0x7C, 0xF9, 0x20)
static const CLSID kQueryParserManager = {0x5088B39A, 0x29B4, 0x4D9D, {0x82, 0x45, 0x4E, 0xE2, 0x89, 0x22, 0x2F, 0x66}};

struct IPolicyConfig_ : IUnknown {
    virtual HRESULT __stdcall r1() = 0;
    virtual HRESULT __stdcall r2() = 0;
    virtual HRESULT __stdcall r3() = 0;
    virtual HRESULT __stdcall r4() = 0;
    virtual HRESULT __stdcall r5() = 0;
    virtual HRESULT __stdcall r6() = 0;
    virtual HRESULT __stdcall r7() = 0;
    virtual HRESULT __stdcall r8() = 0;
    virtual HRESULT __stdcall r9() = 0;
    virtual HRESULT __stdcall r10() = 0;
    virtual HRESULT __stdcall SetDefaultEndpoint(PCWSTR id, ERole role) = 0;
};
__CRT_UUID_DECL(IPolicyConfig_, 0xF8679F50, 0x850A, 0x41CF, 0x9C, 0x72, 0x43, 0x0F, 0x29, 0x02, 0x90, 0xC8)
static const CLSID kPolicyConfig = {0x870AF99C, 0x171D, 0x4F9E, {0xAF, 0x0D, 0xE6, 0x3D, 0xF4, 0x0C, 0x2B, 0xC9}};

// secext.h puxa headers que conflitam com wlanapi.h.
extern "C" BOOLEAN WINAPI GetUserNameExW(int format, LPWSTR name, PULONG size);

static const PROPERTYKEY kPropAumid = {{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
static const PROPERTYKEY kPropTarget = {{0xB9B4B3FC, 0x2B51, 0x4A42, {0xB5, 0xD8, 0x32, 0x41, 0x46, 0xAF, 0xCF, 0x25}}, 2};
static const PROPERTYKEY kPropArgs = {{0x436F2667, 0x14E2, 0x4FEB, {0xB3, 0x0A, 0x14, 0x6C, 0x53, 0xB5, 0xB6, 0x74}}, 100};
static const PROPERTYKEY kPropDeviceName = {{0xA45C254E, 0xDF1C, 0x4EFD, {0x80, 0x20, 0x67, 0xD1, 0x46, 0xA8, 0x50, 0xE0}}, 14};
