/* -*- mode: c++ -*- */
#ifndef gdyHitRecord_h
#define gdyHitRecord_h

// Begin local includes
#include <gdyTypes.h>
#include <g3dPoint.h>

// End local includes

class gdyHitRecord
{
public:

    virtual uint InstanceId() const { return 0; };

    // Converts integer bits to enum...
    static gdySurfType GetSurfType(int n);
    // Converts integer bits to bool and back
    static bool IsExcludedLowerDimEntity(int n);
    static int  ExcludedLowerDimEntity(bool tf);

    // Constructor, Destructor
    gdyHitRecord(gdyHitRecType);
    gdyHitRecord(gdyHitRecType, float depth, const g3dPoint& sample);
    virtual ~gdyHitRecord();
    virtual bool IsEqual(const gdyHitRecord& other)const;

    void SetType(gdyHitRecType in) { type = in; }
    // Query
    gdyHitRecType HitRecType() const { return type; }

    const float& Depth() const { return depth; }
    const g3dPoint& Sample() const { return sample; }
    float GetX() const { return sample.GetX(); }
    float GetY() const { return sample.GetY(); }
    float GetZ() const { return sample.GetZ(); }
    void SetSample(const g3dPoint& sam) { sample = sam; }

private:
    gdyHitRecType type; // 8, 2

protected:
    g3dPoint sample; // 12, 3; 16, 4; 20, 5; 24, 6
    float depth; // 28, 7
};

#endif /* gdy_HitRecord_h */