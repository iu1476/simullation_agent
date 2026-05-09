/* -*- mode: c++ -*- */
#ifndef odiKElementArg_h
#define odiKElementArg_h
//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <QString>
#include <cowListInt.h>
#include <cow2DArrayInt.h>
#include <cowListString.h>

#include <cowArrayCOW.h>

class odiKElementArg
{
public:
    odiKElementArg(
        QString meshType,
        const cowListInt& elementLabels,
        const cow2DArrayInt& elementConns,
        int numSectionPts,
        QString catLabel,
        const cowListString& locationLabels,
        int averagingRegion
    );
    odiKElementArg() 
        :   numSectionPts(0), 
            m_averagingRegion(0), 
            _elementConns(0, 0) 
    {

    }
    ~odiKElementArg();
    //
    // Class methods
    //
    inline uint NumElements() const { return _elementLabels.Length(); }
    inline cowListInt  ConstGetLabels() const { return _elementLabels; }
    inline cow2DArrayInt  ConstGetConns() const { return _elementConns; }
    inline QString meshType() const { return _meshType; }
    inline int NumSectPts() const { return numSectionPts; }
    inline QString CategoryLabel() const { return _categoryLabel; }
    inline const cowListString& LocationLabels() const { return _locationLabels; }
    inline int AveragingRegion() const { return m_averagingRegion; }

    virtual odiKElementArg* Copy() const;

private:
    cow2DArrayInt _elementConns; // 0
    cowListInt _elementLabels; // 24
    QString _meshType; // 56, 7; 64, 8
    int numSectionPts; // 72, 18
    QString _categoryLabel; // 80, 10; 88, 11
    cowListString _locationLabels; // 96
    int m_averagingRegion; // 128, 32
};

COWARRAYCOW2_DECL(odiKElementArg, cowVirtual);

#endif // #ifndef odiKElementArg_h