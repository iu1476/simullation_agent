/* -*- mode: c++ -*- */
#ifndef qreKRegionToolset_h
#define qreKRegionToolset_h

//
// Forward Declarations
//
class qreKPytModule;
class qreKQueryClient;
//
// Begin Local Includes
//
#include <qreKModeFactory.h>
#include <gslPoint.h>
#include <omiSingleton.h>

//
// Constants
//

//
// Forward Declarations
//

//
// Class definition
//

class qreKQueryToolset : public omiSingleton<qreKQueryToolset>
{
    friend class omiSingleton<qreKQueryToolset>;
    qreKQueryToolset();

public:
    ~qreKQueryToolset();


    // Set and Get Client
    void SetClient(qreKQueryClient* c) { client = c; }
    qreKQueryClient* GetClient() { return client; }

    void SetDistance(double distance) { _distance = distance; }
    double Distance() const { return _distance; }

    void SetIsSubProcedure(bool tf) { _isSubProcedure = tf; }
    bool IsSubProcedure() const { return _isSubProcedure; }

    void SetHighlightLevel(int hl) { _highlightLevel = hl; }
    int HighlightLevel() const { return _highlightLevel; }

    void SetOffsetVectorMode(bool tf) { _offsetVectorMode = tf; }
    bool OffsetVectorMode() const { return _offsetVectorMode; }

    void SetCoordsMode(bool tf) { _coordsMode = tf; }
    bool CoordsMode() const { return _coordsMode; }

    const gslPoint& OffsetPoint() const {return _offsetPoint;}
    void SetOffsetPoint(const gslPoint& point) { _offsetPoint = point; }

    const gslPoint& Point() const { return _point; }
    void SetPoint(const gslPoint& point) { _point = point; }
    //
    // Get Python module of the toolset
    //
    qreKPytModule* PytModule() { return pytModule; }

private:
    qreKPytModule* pytModule; // 0, 0python module
    qreKQueryClient* client; // 8, 1
    qreKModeFactory factory; // 16

    bool _offsetVectorMode;// 24
    bool _coordsMode;// 25

    double _distance; // 32, 4 
    gslPoint _offsetPoint; // 40
    gslPoint _point; // 80

    bool _isSubProcedure; // 120 for letting qreKDistanceProc know that it is a sub-procedure
    int _highlightLevel; // 124, -1 to set a different highlight color when used as sub-procedure (-1 default)
};

#endif  // #ifdef qreKQueryToolset_h