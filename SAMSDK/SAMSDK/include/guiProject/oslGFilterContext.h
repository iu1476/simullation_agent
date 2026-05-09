#ifndef oslGFilterContext_h
#define oslGFilterContext_h

// Begin Local Includes

#include <sesCPickGC.h>
#include <g3dTypes.h>

class oslGFilterContext
{
public:
	bool  isoLines; // 0, 0
	bool  pickClosest; // 1
	bool  pickPreselect; // 2
	sesCPickThruEnum pickThru; // 4, 1
	g3dHitCriteriaEnum pickCrossing; // 8, 2
	sesCPickApertureTypeEnum pickShape; // 12, 3
	int enableFlags; // 16, 4
	int currentFilters; // 20, 5
	int defaultFilters; // 24, 6
	int enabledFilters; // 28, 7

	oslGFilterContext();
	~oslGFilterContext() {}

	bool operator == (const oslGFilterContext& context);
};

#endif