#ifndef rfmExc_h
#define rfmExc_h

// Begin Local Includes
#include <nexExceptionHandling.h>
#include <nexTextException.h>
#include <QString>
// End Local Includes

QString rfmExcSystemText(const char* facility);

void rfmIssueWritingToReadOnlyException();

#define RFM_RAISE_ERROR(T) SAM_THROW(nexTextException(T));

#define RFM_RAISE_SYSTEM_ERROR(F) { \
        nexTextException exc(rfmExcSystemText(F)); \
        SAM_THROW(exc); \
        }

#endif
