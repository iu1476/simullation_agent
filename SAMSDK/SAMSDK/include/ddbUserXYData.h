/* -*- mode: c++ -*- */
#ifndef ddbUserXYData_h
#define ddbUserXYData_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <BasicConstants.h>
#include <uddUserXYDataShortcut.h>
#include <uddUserXYData.h>
#include <cowListListFloat.h>
#include <cowCOW.h>

//  
// Class: ddbUserXYData
// 

class ddbUserXYData
{
public:
    ddbUserXYData(const uddUserXYDataShortcut&);
    ~ddbUserXYData();

    // Access methods
    const QString& dataName()                   const;
    int                size()                       const;
    uddXYSourceTypeEnm  sourceType()                 const;
    const QString& sourceFileName()             const;
    const QString& sourceDescription()          const;
    const QString& contentDescription()         const;
    const QString& positionDescription()        const;
    const QString& xAxisLabel()                 const;
    const QString& yAxisLabel()                 const;
    const QString& legendLabel()                const;
    float               x(int index)               const;
    float               y(int index)               const;
    const uddPairEntry& dataPairEntry(uint index)  const;
    const uddPairList& dataList()                   const;

    // Helper function
    QString description() const;
    const uddUserXYData& constUserXYData() const;
    void loadData(float*& xVals,
        float*& yVals,
        int& numVals,
        int*& dupLocs,
        int& numDups) const;

    // Set Methods
    void  setDataName(const QString& name);
    void  setSourceType(const uddXYSourceTypeEnm  src);
    void  setSourceFileName(const QString& src);
    void  setSourceDescription(const QString& desc);
    void  setContentDescription(const QString& desc);
    void  setPositionDescription(const QString& desc);
    void  setXAxisLabel(const QString& label);
    void  setYAxisLabel(const QString& label);
    void  setLegendLabel(const QString& label);
    void  appendDataEntry(const float x, const float y);
    void  appendDataEntry(const uddPairEntry&);
    void  setIsScalar(const bool flag);
    void  setScalar(const float number);
    void  setDataList(const uddPairList& dataIn);
    void  setDataList(const float* xVals,
        const float* yVals,
        int numVals,
        const int* dupLocs,
        int numDups);

    void  setXYData(const uddUserXYData& xyData);

    void  setAttr(uddXYSourceTypeEnm src,
        const QString& srcFile,
        const QString& srcDesc,
        const QString& cntDesc,
        const QString& posDesc,
        const QString& xAxisLbl,
        const QString& yAxisLbl,
        const QString& lgndLbl);

    uddUserXYDataShortcut Shortcut() const { return shortcut; }

    bool operator== (const ddbUserXYData& rhs) const;
    bool operator!= (const ddbUserXYData& rhs) const;

    // Temperal Hack for delete for odb file ?
    bool IsDeletedFlag() const;
    void SetIsDeletedFlag(bool in);

private:
    uddUserXYDataShortcut shortcut;
};

// Define class handler
COWCOW_DECL(ddbUserXYData);

#endif