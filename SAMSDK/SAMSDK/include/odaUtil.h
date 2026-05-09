#ifndef odaUtil_h
#define odaUtil_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <odbTypes.h>
#include <odbEnum.h>

//
// Begin Forward Declarations
//
class omuPrimArray;
class omuPrimTuple;
class omuPrimitive;
class uddUserXYData;

odbSequenceSequenceFloat getSeqSeqDoubleFromArray(omuPrimArray& seqSeqDat);

// seq float/int/string from tuple
odbSequenceSequenceFloat getSeqSeqDoubleFromTuple(omuPrimTuple& seqSeqDat);
odbSequenceSequenceSequenceFloat getSeqSeqSeqDoubleFromTuple(omuPrimTuple& seqSeqSeqDat);

odbSequenceSequenceInt getSeqSeqIntFromTuple(omuPrimTuple& seqSeqDat);

odbSequenceString getSeqStringFromTuple(omuPrimTuple& seqSeqDat);

odbSequenceFloat getSeqFloatFromTuple(omuPrimTuple&);

odbSequenceSequenceElementFace getSeqSeqFaceFromTuple(omuPrimTuple& seqSeqDat);
odbSequenceElementFace getSeqFaceFromTuple(omuPrimTuple& seqSeqDat);


// tuple from seq float/int
omuPrimitive* getTupleFromSeqDouble(const odbSequenceFloat& data);
omuPrimitive* getTupleFromSeqDouble(const odbSequenceDouble& data);
omuPrimitive* getTupleTupleFromSeqSeqDouble(
    const odbSequenceSequenceFloat& data);
omuPrimitive* getTupleTupleFromSeqSeqDouble(
    const odbSequenceSequenceDouble& data);

// element labels / faces from meshSurf side
odbSequenceInt getElLabelsFromMeshSurf(omuPrimTuple& meshSurfSide);
odbSequenceElementFace getFaceListFromMeshSurf(omuPrimTuple& meshSurfSide);
QString  getInstanceNameFromMeshSurf(omuPrimTuple& meshSurfSide);

class odaUtil
{
public:
    static void odaCalc3dNorLinStress(const uddUserXYData&,
        float, float, float, float,
        int,
        float&, float&, float&);
    static void odaCalc3dS22LinStress(const uddUserXYData&,
        float, float, float, float,
        int,
        float&, float&, float&);
    static void odaCalc3dS33LinStress(
        const uddUserXYData&,
        float, float, float, float,
        int,
        float&, float&, float&
    );
    static void odaCalc3dS12LinStress(
        const uddUserXYData&,
        float, float, float, float,
        int,
        float&, float&, float&
    );
};

#endif // odaUtil_h