// Os mesmos cabeçalhos que o macui.wh.cpp inclui, na mesma ordem.
//
// Eles precisam entrar antes de falso.h: os redirecionamentos definidos lá são macros, e
// só podem atingir o código do mod, nunca as declarações do Windows. Se o mod passar a
// incluir um cabeçalho novo que declare uma função redirecionada, acrescente-o aqui.
#pragma once

#include <windhawk_api.h>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-W#warnings"
#include <winsock2.h>
#pragma clang diagnostic pop
#include <ws2ipdef.h>

#ifdef _WIN64
#include <ocidl.h>
#include <xamlom.h>
#endif
#undef GetCurrentTime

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
#include <dxgi1_2.h>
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
#include <winrt/Windows.System.Threading.h>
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
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <thread>
#include <vector>
