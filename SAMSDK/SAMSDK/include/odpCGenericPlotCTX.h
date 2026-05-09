/* -*- mode: c++ -*- */
#ifndef odpCGenericPlotCTX_h
#define odpCGenericPlotCTX_h

//
// Begin local includes
//
#include <odpCUtils.h>
#include <odpCEnums.h>

//
// SECTION: odpCGenericPlotCTX class definition
//

class odpCGenericPlotCTX
{
public:
    odpCGenericPlotCTX();
    odpCGenericPlotCTX(const odpCGenericPlotCTX&);
    virtual ~odpCGenericPlotCTX();

    // Operators
    bool operator==(const odpCGenericPlotCTX&) const;
    bool operator!=(const odpCGenericPlotCTX&) const;
    const odpCGenericPlotCTX& operator=(const odpCGenericPlotCTX&);

    // Maintenance methods

    // These two methods are used to track whether the object has been used
    // to create a plot.
    void SetAccessed() { accessed = true; }
    bool Accessed() const { return  accessed; }

    void UpdateModifyCount() { modifyCount = odpCUtils::Instance().UpdateMaxObjectCount(); }
    uint ModifyCount() const { return  modifyCount; }

private:
    // counter used for display lists
    uint modifyCount; // 8, 2
    bool accessed; // 12
};

#endif /* odpCGenericPlotCTX_h */