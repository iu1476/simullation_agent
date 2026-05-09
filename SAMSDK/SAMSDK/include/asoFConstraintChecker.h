/* -*- mode: c++ -*- */
#ifndef asoFConstraintChecker_h
#define asoFConstraintChecker_h

// Begin Local Includes

//
// Forward Declarations
//
class gslPoint;
class gslMatrix;
class gslVector;
class asoFCollector;
class asoFTransformData;

//
// Class definition
//

class asoFConstraintChecker
{
public:

    //    static bool Check(const asoFCollector* col,
    //                      const gslMatrix& xform,
    //		      gslMatrix& allowableXform);


    static bool Check(const asoFCollector* col,
        const asoFTransformData& tData,
        asoFTransformData& allowabletData);

    static bool CheckTranslation(const asoFCollector* col,
        const gslVector& translation,
        gslVector& allowableTranslation);

    static bool CheckRotation(const asoFCollector* col,
        const gslPoint& point,
        const gslVector& rotationAxis);

};


#endif  // #ifdef asoFConstraintChecker_h