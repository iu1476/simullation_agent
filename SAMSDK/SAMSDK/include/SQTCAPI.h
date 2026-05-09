#ifndef SQTCAPI_h
#define SQTCAPI_h

#ifdef WIN32
    #ifdef SQTC_EXPORTS
    #define SQTCAPI __declspec(dllexport)
    #else
    #define SQTCAPI __declspec(dllimport)
    #endif
#else
    #define SQTCAPI
#endif

#endif
