// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include <ShlObj.h>
#include <Unknwn.h>
#include <ocidl.h>
#include <shlwapi.h>

#pragma comment(lib, "shlwapi.lib")

class __declspec(uuid("025A5937-A6BE-4686-A844-36FE4BEC8B6F")) TestCPLPage;

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

STDAPI DllCanUnloadNow(void) {
    return S_FALSE;
}

STDAPI DllRegisterServer(void) {
	// Registers CLSID and other registry keys here
    return S_OK;
}

STDAPI DllUnregisterServer(void) {
    return S_OK;
}

STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) {
    if (IsEqualCLSID(rclsid, __uuidof(TestCPLPage))) {
        return CLASS_E_CLASSNOTAVAILABLE;
    }
    return CLASS_E_CLASSNOTAVAILABLE;
}


class CTestPage : public IObjectWithSite {
public:
    STDMETHODIMP SetSite(IUnknown* pUnkSite) override {
        if (pUnkSite) {

        }
        return S_OK;
	}

    STDMETHODIMP GetSite(REFIID riid, void** ppvSite) override {
        return m_spSite->QueryInterface(riid, ppvSite);
    }
private:
    IUnknown* m_spSite = nullptr;
};