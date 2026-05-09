#ifndef RGNAPI_h
#define RGNAPI_h

#ifdef _WINDOWS
#ifdef RGNDLL_EXPORTS
#define RGNAPI __declspec(dllexport)
#else
#define RGNAPI __declspec(dllimport)
#endif
#else
#define RGNAPI __attribute__((visibility("default")))
#endif
#endif

