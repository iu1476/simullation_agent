#ifndef SQTGAPI_h
#define SQTGAPI_h

#ifdef _WINDOWS
#ifdef SQTGDLL_EXPORTS
#define SQTGAPI __declspec(dllexport)
#else
#define SQTGAPI __declspec(dllimport)
#endif
#else
#define SQTGAPI __attribute__((visibility("default")))
#endif
#endif