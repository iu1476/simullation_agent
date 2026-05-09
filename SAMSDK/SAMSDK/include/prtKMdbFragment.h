/* -*- mode: c++ -*- */
#ifndef prtKMdbFragment_h
#define prtKMdbFragment_h

//
// Includes
//

//begin local includes

#include <basMdbFragment.h>
/*todo
#include <ptsKSymConst.h>
*/
// Forward Declarations
class brpAcisIntObj;
class omuArguments;

//
// Class definition
//


class prtKMdbFragment : public basMdbFragment
{
public:

    prtKMdbFragment();
    ~prtKMdbFragment();


    omuPrimitive* Copy() const;

    // do not trigger queries for openXXX methods
    QString CommandPath(
        const QString& path,
        const QString& method,
        omuArguments& args) const;

    omuPrimitive* OpenAcis(omuArguments&);
    omuPrimitive* OpenIges(omuArguments&);
    omuPrimitive* OpenStep(omuArguments&);
    /* todo
    omuPrimitive* OpenVda(omuArguments&);
    omuPrimitive* OpenCatia(omuArguments&);
    omuPrimitive* OpenCatiaV5(const QString& fileName,
        ptsKGMFormConst topology,
        QString& units,
        bool uniteCATPart,
        int PID,
        int PName,
        const QString& xmlFileName,
        bool useServer);
    omuPrimitive* OpenParasolid(omuArguments&);
    omuPrimitive* OpenProE(omuArguments&);
    omuPrimitive* OpenElysiumNeutral(omuArguments&);
    */
    omuPrimitive* GetAcisObj();

private:

    void ResetBlankedIgesFile(QString fileName, QString strUpPath);

    bool ReadFromImportHolder(const QString& fileName,
        const QString& fileType,
        bool readTransform = false,
        bool deleteFileAfterRead = false);

};

#endif  // #ifdef prtKMdbFragment