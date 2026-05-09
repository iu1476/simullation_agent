// rgnKDialogStep.h
#ifndef rgnKDialogStep_h
#define rgnKDialogStep_h

#include <modCDialogStep.h>
#include <rgnCTypes.h>
#include <rgnCRegionType.h>

class rgnKDialogStep : public modCDialogStep {
public:
	rgnKDialogStep(const QString& name, int sequence, rgnCRegionTypeEnum en);

	void SetRegionType(rgnCRegionTypeEnum en);
	rgnCRegionTypeEnum GetRegionType() const;

	void GenerateFormBasedOnRegion();

private:
	rgnCRegionTypeEnum regionType; 

};

#endif // rgnKDialogStep_h