#ifndef SVAGMODGAPI_h
#define SVAGMODGAPI_h

#include <qglobal.h>

#ifdef Q_OS_WINDOWS
#ifdef SVAGMODGDLL_EXPORTS
#define SVAGMODGAPI __declspec(dllexport)
#else
#define SVAGMODGAPI __declspec(dllimport)
#endif
#else
#define SVAGMODGAPI __attribute__((visibility("default")))
#endif

#endif