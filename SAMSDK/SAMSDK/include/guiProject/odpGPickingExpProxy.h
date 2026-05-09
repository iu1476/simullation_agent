#ifndef odpGPickingExpProxy_h
#define odpGPickingExpProxy_h

// Begin local includes
#include <qryGProxy.h>
#include <dgbCEnums.h>

// Forward Declarations
class omuPrimList;

// Class definition

class odpGPickingExpProxy : public qryGProxy
{
public:
    odpGPickingExpProxy();
    ~odpGPickingExpProxy();

    // Access methods
    void SetPickingExpression(omuPrimTuple&);
    void SetPathPickingExpression(omuPrimList&);
    void SetEdgePickingExpression(omuPrimList&);
    dgbCSelectTypeEnm GetPickingType();
    bool GetPicksFromOASelectionsFlag();

protected:
    void ResetQuery();

private:
    // Copy constructor and operators with no definitions:
    odpGPickingExpProxy(const odpGPickingExpProxy&);
    odpGPickingExpProxy& operator=(const odpGPickingExpProxy&);
    int operator==(const odpGPickingExpProxy&) const;
    int operator!=(const odpGPickingExpProxy&) const;
};

#endif  // #ifdef odpGPickingExpProxy_h