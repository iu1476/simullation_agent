#ifndef odbUtil_h
#define odbUtil_h

// Begin local includes
#include <cow2DArrayDouble.h>
#include <odbTypes.h>
#include <odbEnum.h>
// Forward declarations
class ddbAssembly;
class odbSet;
class odbInstance;
class odbMesh;
class ddbSet;
class rgnCRegion;
struct odiKSubsetStruct;
template <class A> class cowList;
typedef cowList<odiKSubsetStruct> odiKSubsetStructList;
typedef odiKSubsetStructList ddbSubsetStructList;
class odbDatumCsys;
class dtmCDatumRef;

class odbUtil
{
public:

    static void EnforceComponentNames(const QString& name,
        odbSequenceString& componentLabels,
        const odbSequenceString& validLabels);

    static void CheckTransform(
        const odbSequenceSequenceSequenceFloat& coordSystem,
        int numDat);

    // model util
    static bool AssemblyHasInstanceName(const ddbAssembly& assy,
        const QString& instanceName);

    static QString InstanceNameFromMeshIndex(const ddbAssembly assy,
        int meshIndex);

    static odbInstance InstanceFromMeshIndex(const ddbAssembly assy,
        int meshIndex);

    static QString InitialStepName();

    static void SplitSurfaceByType(const odbSequenceInt& labels,
        const odbSequenceElementFace& faces,
        const odbMesh& mesh,
        ddbSubsetStructList& subsets);

    // General utilities
    static cow2DArrayDouble Seq2Cow(const odbSequenceSequenceFloat&);
    static cow2DArrayDouble Seq2Cow(const odbSequenceSequenceDouble&);
    static cow2DArrayDouble Seq2CowIrregular(const odbSequenceSequenceFloat&);
    static cow2DArrayDouble Seq2CowIrregular(const odbSequenceSequenceDouble&);
    static odbSequenceSequenceFloat Cow2Seq(const cow2DArrayDouble&);
    static odbSequenceSequenceDouble Cow2SeqDouble(const cow2DArrayDouble&);

    static odbSet RegionToOdbSet(const rgnCRegion& dset);
    static odbDatumCsys DatumToOdbDatumCsys(const dtmCDatumRef& dref, const QString& shortcutPath);

    static odbSequenceInt SortUndupl(const odbSequenceInt&); // sort and remove duplicates

};

#endif // odbUtil_h