/* -*- mode: c++ -*- */
#ifndef skcKBaseProcedure_h
#define skcKBaseProcedure_h

//
// Begin Local Includes
//
#include <modCPickProcedure.h>


//
// Forward Declarations
//
class modCDialogStep;
class modCStep;
class gslPoint;
class skcVertex;
class skcGeom;
//
// Class definition
//

class skcKBaseProcedure : public modCPickProcedure
{
public:
    // Constructors, Destructor

    skcKBaseProcedure();
    ~skcKBaseProcedure();

    virtual void DirectManipulationHook(
        const gslPoint& pnt,
        bool MB1pressed
    ) 
    {

    };
    virtual void PrePickHook() {};
    virtual bool DisableDragRectangle()const { return false; }
    virtual void ProcessOptionSelection(int option) {};

protected:
    // step name resource identifier
    // step to execute
    bool KickoffFirstStep(
        const QString& name,
        modCStep* step = nullptr
    );   

    bool KickoffNextStep(const modCStep& step);
    virtual void AddSpecialOptions() {}
    void AddMidPointConstraintOnGeom(const skcVertex* vert, const skcGeom* geom) const;

private:
    QString firstName; // 1848, 231; 1856, 232
    modCStep* firstStep;// 1864, 233

    modCDialogStep* monitorStep; // 1872, 234
    static bool showWarning;
};

#endif  // #ifdef skcKBaseProcedure_h
