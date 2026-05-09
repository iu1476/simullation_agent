/*   -*- mode: c++ -*-   */
#ifndef inpModelParameters_h
#define inpModelParameters_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpModelParameters
//
// Description:  max parameters of the model
//

// Includes

// Forward declarations

// Begin local includes
#include <cowMapString2Int.h>

// Class definition

class inpModelParameters
{
    friend class inpModelParameterVisitor;
    friend class inpKImporter;
public:

    inpModelParameters()
        : _maxDepVar(1),
        _maxTempPts(1),
        _maxGaussPts(1),
        _isSymModelGen(false),
        _hasTemperatureElms(false),
        _isImported(false),
        _staticNonlinear(false),
        _hasImportedParts(false),
        _featureEnhanced(false)
    { }

    int getNumDepVars() const;
    int getNumTempPts() const;
    int getNumGaussPts() const;

    bool isSymModelGen() const;
    bool hasTemperatureElms() const;
    bool isImported() const;
    bool isStaticNonlinear() const;
    bool hasImportedParts() const;
    bool isFeatureEnhanced() const;

    int getTableSize(const QString& a_tableName) const;
    // Need a handle to determine if a coordinate system is
    // rectangular *from the distribution* so we have to track it.
    bool isCsysRectangular(const QString& a_distributionName) const;

private:

    // Members

    int _maxDepVar;     // Maximum number of solution dependent variables
    int _maxTempPts;    // Maximum number of temperature pts through beams & shells
    int _maxGaussPts;   // Maximum number of Gauss Points

    bool _isSymModelGen;
    bool _hasTemperatureElms;
    bool _isImported;
    bool _staticNonlinear;
    bool _hasImportedParts;
    bool _featureEnhanced;
    cowMapString2Int _cowTable2Num;
    cowMapString2Int _cowRectOrient; // Map of Distribution Name on
  // orientation to bool (int) indicating whether system is rectangular
};

//---------------------------------------------------------------------------->
inline int
inpModelParameters::getNumDepVars() const
//---------------------------------------------------------------------------->
{
    return _maxDepVar;
}

//---------------------------------------------------------------------------->
inline int
inpModelParameters::getNumTempPts() const
//---------------------------------------------------------------------------->
{
    return _maxTempPts;
}

//---------------------------------------------------------------------------->
inline int
inpModelParameters::getNumGaussPts() const
//---------------------------------------------------------------------------->
{
    return _maxGaussPts;
}

//---------------------------------------------------------------------------->
inline bool
inpModelParameters::isSymModelGen() const
//---------------------------------------------------------------------------->
{
    return _isSymModelGen;
}

//---------------------------------------------------------------------------->
inline bool
inpModelParameters::hasTemperatureElms() const
//---------------------------------------------------------------------------->
{
    return _hasTemperatureElms;
}

//---------------------------------------------------------------------------->
inline bool
inpModelParameters::isImported() const
//---------------------------------------------------------------------------->
{
    return _isImported;
}

//---------------------------------------------------------------------------->
inline bool
inpModelParameters::isStaticNonlinear() const
//---------------------------------------------------------------------------->
{
    return _staticNonlinear;
}


//---------------------------------------------------------------------------->
inline bool
inpModelParameters::hasImportedParts() const
//---------------------------------------------------------------------------->
{
    return _hasImportedParts;
}

//---------------------------------------------------------------------------->
inline bool
inpModelParameters::isFeatureEnhanced() const
//---------------------------------------------------------------------------->
{
    return _featureEnhanced;
}

//---------------------------------------------------------------------------->
inline int
inpModelParameters::getTableSize(const QString& a_tableName) const
//---------------------------------------------------------------------------->
{
    int n(0);
    if (_cowTable2Num.IsMember(a_tableName))
        n = _cowTable2Num.ConstGet(a_tableName);
    return n;
}

//---------------------------------------------------------------------------->
inline  bool
inpModelParameters::isCsysRectangular(const QString& a_distributionName) const
//---------------------------------------------------------------------------->
{
    if (_cowRectOrient.IsMember(a_distributionName))
        return _cowRectOrient.ConstGet(a_distributionName);
    return false;
}
#endif /* inpModelParameters_h */
