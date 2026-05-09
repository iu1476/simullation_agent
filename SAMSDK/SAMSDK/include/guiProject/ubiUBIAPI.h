#ifndef UBIAPI_h
#define UBIAPI_h

#ifdef _WINDOWS
#ifdef UBIDLL_EXPORTS
#define UBIAPI __declspec(dllexport)
#else
#define UBIAPI __declspec(dllimport)
#endif
#else
#define UBIAPI __attribute__((visibility("default")))
#endif
#endif

