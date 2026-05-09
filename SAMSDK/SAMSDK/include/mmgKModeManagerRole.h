/* -*- mode: c++ -*- */
#ifndef mmgKModeManagerRole_h
#define mmgKModeManagerRole_h

//
// Includes
//
// Begin local includes
#include <oslKDirectManipulationClient.h>
#include <mmgKKerSrvrBase.h>
#include <mmgKGuiClntBase.h>
#include <omuPrimitive.h>


//
// forward declarations
//
class mdmC_MouseInfo;
class mmgKModeManagerRole;
class mmgKStrategy;
class modCMode;
class omuArguments;

typedef omuPrimitive* (*abaMdbCallback)(omuArguments&);

//
// Class definitions
//

class mmgKModeDMClient : public oslKDirectManipulationClient
{
public:

    // Constructor.
    mmgKModeDMClient(mmgKModeManagerRole& role)
        :   oslKDirectManipulationClient(), 
            m_role(role) 
    {

    }

    // Destructor.
    ~mmgKModeDMClient();

    // Returns the receiver ID for direct manipulations for modes.
    virtual int GetId();

    // Performs direct manipulations in viewport(s) based on the given
    // information; returns true if manipulations are performed and the
    // information should not be given to the next direct manipulation client.
    virtual bool DirectManipulation(const mdmCDirectManipInfo&);

private:
    // Data member.
    mmgKModeManagerRole& m_role; // 8, 1
};


class mmgKModeManagerRole : public mmgKKerSrvrBase
{
public:
    friend class mmgKStrategy;
    friend class mmgKModeDMClient;

    // Constructors, Destructor
    mmgKModeManagerRole();
    ~mmgKModeManagerRole();
    static mmgKModeManagerRole* Instance();

    //
    // New Modes interface
    //
    virtual int InstallMode(const void*);
    virtual int CancelMode(const void*);
    virtual int ModeStateChange(const void*);
    virtual int StepStateChange(const void*);
    virtual int OptionCB(const void*);
    virtual int CheckBailout(const void*);
    virtual int BgColor(const void*);
    virtual int ExecutePickStep(const  void*);
    virtual int ExecuteLoopPickStep(const  void*);
    virtual int ExecuteOrderedPickStep(const  void*);
    virtual int ReexecutePickStep(const  void*);
    virtual int ClearPickStack(const  void*);
    virtual int EndPicking(const  void*);
    virtual int SuspendPickStep(const  void*);
    virtual int ResumePickStep(const  void*);
    virtual int CancelPickStep(const  void*);
    virtual int ExecuteSketchStep(const  void*);
    virtual int SuspendSketchStep(const  void*);
    virtual int ResumeSketchStep(const  void*);
    virtual int CancelSketchStep(const  void*);
    virtual int ClearSketchStack(const  void*);
    virtual int EndSketching(const  void*);
    virtual int DeactivateSketching(const  void*);

    //
    // Non-Messaging interface
    //
    void Initialize();

    // Returns the direct manipulation client for modes.
    mmgKModeDMClient& GetDirectManipClient() { return m_modeDMC; }


    void RegisterMdbCallback(abaMdbCallback fptr) { m_mdbCallback = fptr; }
    void ExecuteMdbCallback();

    void SetDdbVersion(int ver) { m_ddbversion = ver; }

    const modCMode* GetCurrentMode() const
    {
        return ((stack != 0) ? stack->mode : 0);
    }

    //
    // A mode stack. This used to keep track of the modes as they are
    // installed, canceled from the Kernel
    // (had to make this public to shut-up SGI)
    struct StackEntry
    {
        modCMode* mode;
        struct StackEntry* next;
        //
        // Constructor.
        //
        StackEntry(
            modCMode* _mode,
            struct StackEntry* _next
        ) :
            mode(_mode), next(_next)
        {};

        StackEntry* Push(modCMode* _mode)
        {
            return new StackEntry(_mode, this);
        };

        StackEntry* Pop() 
        {
            struct StackEntry* temp = next;
            delete this;
            return temp;
        };

        StackEntry* Top() 
        {
            return this;
        }
    };

private:

    //
    // Throttleing information
    //
    //    bool pointerPositionRecd;
    //    bool RendererIsReady;
    //    mdmC_MouseInfo lastPointerPosition;


    class mmgKGuiClient : public mmgKGuiClntBase
    {
    public:
        // constructor/destructor
        mmgKGuiClient();
        ~mmgKGuiClient();
    private:
        // copy and assignment not provided
        // explicitly not provided
        mmgKGuiClient(const mmgKGuiClient&);
        // explicitly not provided
        mmgKGuiClient& operator=(const mmgKGuiClient&);
    };


    mmgKStrategy* strategy; // 56, 7
    mmgKModeDMClient m_modeDMC; // 64, 

    int m_ddbversion; // 80, 20

    StackEntry* stack; // 88, 11

    //added to solve dependency problem mmg/ker cannot depend on KER
    abaMdbCallback m_mdbCallback; // 96, 12

    static mmgKModeManagerRole* TheModeRole;

public:
    mmgKGuiClient* proxy; // 104, 13
};

#endif  // #ifdef mmgKModeManagerRole_h