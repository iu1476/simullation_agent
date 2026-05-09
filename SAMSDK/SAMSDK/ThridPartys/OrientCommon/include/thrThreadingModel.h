#ifndef thrThreadingModel_h
#define thrThreadingModel_h

// Use this header file to dictate the threading model in use. Current options
// are windows threads (SAM_WINTHREADS) and posix threads (SAM_PTHREADS). 
// OpenMP is another possibility, but as too many compilers lack C or C++ 
// support at this time, it is only for testing. In addition the option of having
// no threads is defined by SAM_NOTHREADS. This is used to handle HPUX 10.20 and 
// any other possible machines that do not support threads.

#if defined WIN32
#    define SAM_WINTHREADS
#else
#    define SAM_PTHREADS
#endif

#endif // thrThreadingModel_h
