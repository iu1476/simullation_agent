/*   -*- mode: c++ -*-   */
#ifndef aifSubmodel_h
#define aifSubmodel_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifSubmodel.h
//
// 

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kbcCBC.h>
#include <kloCLoad.h>
#include <cowListString.h>

// Forward declarations

// Class definition

class aifSubmodel: public akwKeyword
{
public:
    enum SubmodelTypeEnum{          // someday there will be more
        STRESS_BASED,
        NODE_BASED
    };

    aifSubmodel(bool shell2Solid, const kbcCBC& bc, 
                   const QString& regionName);
    aifSubmodel(const kloCLoad& load, 
                   const QString& regionName);
        
    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;
    
    bool IsEqual(const kbcCBC& bc);
    bool IsEqual(const kloCLoad& load);
    
    void AppendRegion(const QString& r) {regionNames.Append(r);}

private:
    bool shellToSolid;
    QString globalDrivingRegion;
    double shellThickness;
    double absoluteExteriorTolerance;
    double exteriorTolerance;
    cowListString regionNames;
    SubmodelTypeEnum submodelType;
};

#endif /* aifSubmodel_h */
