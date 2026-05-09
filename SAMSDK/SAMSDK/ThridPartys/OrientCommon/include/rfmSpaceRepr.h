#ifndef rfmSpaceRepr_h
#define rfmSpaceRepr_h

#include <rfmIOS.h>
#include <rfmHandle.h>
#include <omiTidyPtr.h>

class rfmSpaceRepr : public rfmIOS
{
public:
	rfmSpaceRepr();
	virtual ~rfmSpaceRepr();

public:
	virtual rfmHandle Handle() const = 0;
	virtual size_t Allocation() const = 0;
	virtual void Truncate(size_t length) = 0;

};

OMI_TIDY_PTR_DECL(rfmSpaceRepr);

#endif