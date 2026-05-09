#ifndef OmnPragma_h
#define OmnPragma_h

// We define default values for the following macros the convenience
// of building AFC (Abaqus For Catia). The values are overridden in
// the config files.

#ifndef WARNING_IGNORE
#define WARNING_IGNORE 4355 4786
#endif

#ifndef WARNING_ERROR
#define WARNING_ERROR 4530 4706
#endif

#pragma warning( disable : WARNING_IGNORE; error : WARNING_ERROR )

#endif // OMNPRAGMA_H
