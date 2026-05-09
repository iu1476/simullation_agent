#ifndef EDTGAPI_h
#define EDTGAPI_h

#ifdef _WINDOWS
#ifdef EDTGDLL_EXPORTS
#define EDTGAPI __declspec(dllexport)
#else
#define EDTGAPI __declspec(dllimport)
#endif
#else
#define EDTGAPI __attribute__((visibility("default")))
#endif
#endif