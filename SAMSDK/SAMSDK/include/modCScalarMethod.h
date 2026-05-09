/* -*- mode: c++ -*- */
#ifndef modCScalarMethod_h
#define modCScalarMethod_h

//
// Begin Local Includes
//
#include <modCMethod.h>
#include <omuPrimString.h>
#include <cowListDouble.h>

//
// Forward declarations
//
class modCPointerDirectivePtr;
class modCAncillaryDirectivePtr;
class modCStringMethodImpl;
//
// Class definition
//

class modCScalarMethod : public modCMethod
{
public:
    modCScalarMethod(
        const QString& deafultValue,
        modCMethodReceiver*,     // the recipient of the data collected 
        modCStringMethodImpl*    // ScalarMethod will delete this memory. 
    );
    virtual ~modCScalarMethod();

    //
    // Standard methods 
    //
    virtual void Execute();
    virtual void Cancel();
    virtual void Suspend();
    virtual void Resume();

    // CommitData is used to force the method  to commit the data
    // It should pass on the responsibility to the method impl
    // and then retrieve the committed data from the method impl
    virtual void CommitData();

    //
    // Method Reciever interface
    //
    virtual void ValueChanged(modCMethod*);
    virtual void Done(modCMethod*);

    //
    // Get the value as a point,string, int, or float.
    //
    void GetPointValue(double&, double&, double&) const;
    void GetArrayValue(cowListDouble&) const;
    int GetIntegerValue()const;
    double GetFloatValue()const;
    QString GetStringValue() const { return stringValue.AsCharPtr(); }

    //utility method used to pull out individual float values from
    //a comma separated list entered as a string

    static void parseFloat(
        const omuPrimString& pnum,
        int& start,
        int fin,
        double& fnum
    );

    void ResetData(const QString& data);

protected:
    omuPrimString stringValue; // 16

private:
    modCStringMethodImpl* methodImpl; // 64, 8
};


#endif  // #ifdef modCScalarMethod_h