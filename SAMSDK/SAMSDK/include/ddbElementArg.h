/* -*- mode: c++ -*- */
#ifndef ddbElementArg_h
#define ddbElementArg_h
//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <QString>
#include <cowListInt.h>
#include <cow2DArrayInt.h>
#include <odiKElementArg.h>

class ddbElementArg
{
public:
    ddbElementArg();
    ddbElementArg(odiKElementArg& arg);
    ddbElementArg(QString meshType,
        const cowListInt& elementLabels,
        const cow2DArrayInt& elementConns,
        int numSectionPts,
        QString catLabel,
        const cowListString& locationLabels,
        int averagingRegion);
    ~ddbElementArg();
    //
    // Class methods
    //
    int NumElements() const;
    int NodesPerElement() const;
    cowListInt  ConstGetLabels() const;
    cow2DArrayInt  ConstGetConns() const;
    const QString& meshType() const;
    int NumSectionPts() const;
    int AveragingRegion() const;
    QString CategoryLabel() const;
    const cowListString& LocationLabels() const;
    odiKElementArgCOW Object() const { return _object; }

private:
    odiKElementArgCOW _object;
};
#endif // #ifndef ddbElementArg_h