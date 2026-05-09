#ifndef sesKAttribColorMapIntObj_h
#define sesKAttribColorMapIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <sesCAttribColorMapCTX.h>

//
// SECTION: Forward declarations 
//
typedef void (*callbackFuncPtr)(void*, const sesCAttribColorMapCTX*);

//
// SECTION: Class definition
//

class sesKAttribColorMapIntObj : public omuInterfaceObj
{
public:
    sesKAttribColorMapIntObj(const omuShortcut&,
        sesCAttribColorMapCTX* context,
        callbackFuncPtr func, void* ptr);
    sesKAttribColorMapIntObj(const sesKAttribColorMapIntObj& copy);
    ~sesKAttribColorMapIntObj();

    static const char* TypeName();    // used for dynamic typing.

    //
    // Get methods
    //
    sesCAttribColorMapCTX* GetContext() { return  context; }
    const sesCAttribColorMapCTX* ConstGetContext() const { return context; }

    //
    // Get Member methods
    //
    omuPrimitive* GetMapType();
    omuPrimitive* GetAttributeColors();
    omuPrimitive* GetOverrides();
    omuPrimitive* GetDefaultOverrides();

    //
    // Set methods
    //
    omuPrimitive* SetValues(omuArguments& args);
    omuPrimitive* UpdateOverrides(omuArguments& args);
    omuPrimitive* SetDefaults(omuArguments& args);

    virtual omuPrimitive* Copy() const;


private:
    sesCAttribColorMapCTX* context; // 584, 73
    void AddOverrides(omuArguments& args, sesCAttribColorMapCTX& ctx);
    void SetAutoColors(omuArguments& args, sesCAttribColorMapCTX& ctx);
    callbackFuncPtr  cbFunc; // 592, 74
    void* cbFuncObj; // 600, 75
};

#endif  // #ifdef sesKAttribColorMapIntObj_h