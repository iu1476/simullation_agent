#ifndef SQTIAPI_h
#define SQTIAPI_h

#ifdef _WINDOWS
#ifdef SQTIDLL_EXPORTS
#define SQTIAPI __declspec(dllexport)
#else
#define SQTIAPI __declspec(dllimport)
#endif
#else
#define SQTIAPI __attribute__((visibility("default")))
#endif
#endif