/* -*- mode: c++ -*- */
#ifndef oslGSelectionManagerRole_h
#define oslGSelectionManagerRole_h


// Begin Local Includes

#include <omiSingleton.h>
#include <oslGGuiServerBase.h>

#include <oslGKerClientBase.h>

#include <oslGDirectManipClientList.h>
#include <oslGDirectManipulationProxy.h>
#include <oslGDMReplyHandlerList.h>
#include <oslGSelectionDMClient.h>


// Forward declarations

class mdmCDirectManipInfo;
class mdmGManipulator;
class oslGDirectManipulationClient;
class oslGDMReplyHandler;
class sesCPickGC;


// Class definition

class oslGSelectionManagerRole
    : public oslGGuiServerBase,
      public omiSingleton<oslGSelectionManagerRole>
{
    friend class omiSingleton<oslGSelectionManagerRole>;

private:

    class oslGKerClient : public oslGKerClientBase
    {
    public:
        oslGKerClient();
        ~oslGKerClient();
    private:
        oslGKerClient( const oslGKerClient & );
        oslGKerClient & operator=( const oslGKerClient & );
    };

    friend class oslGKerClient;

public:

    // Destructor.
    ~oslGSelectionManagerRole();

    // Initializes the role.
    void Initialize();

    // Initializes the object-action infrastructure.
    void InitializeSelection();

    // Registers the given direct manipulation client as one of the priority
    // clients that will always receive manipulator events first.
    void RegisterPriorityClient( oslGDirectManipulationClient &client );

    // Unregisters the given direct manipulation client from the priority
    // client list.
    void UnregisterPriorityClient( oslGDirectManipulationClient &client );

    // Returns the registered priority direct manipulation clients.
    oslGDirectManipClientList & GetPriorityClients()
    { return m_priorityDMClients; }

    // Registers the given direct manipulation client as one of the regular
    // clients that will receive manipulator events when the priority clients
    // do not stop the dispatching of the events.
    void RegisterRegularClient( oslGDirectManipulationClient &client );

    // Unregisters the given direct manipulation client from the regular client
    // list.
    void UnregisterRegularClient( oslGDirectManipulationClient &client );

    // Unregisters all regular direct manipulation clients.
    void UnregisterAllRegularClients();

    // Returns the registered regular direct manipulation clients.
    oslGDirectManipClientList & GetRegularClients()
    { return m_regularDMClients; }

    // Registers the given direct manipulation reply handler.
    void RegisterReplyHandler( oslGDMReplyHandler &handler );

    // Unregisters the given direct manipulation reply handler.
    void UnregisterReplyHandler( oslGDMReplyHandler &handler );

    // Returns the registered direct manipulation reply handlers.
    oslGDMReplyHandlerList & GetReplyHandlers()
    { return m_dmReplyHandlers; }

    // Sends an asynchronous direct manipulation message to the Kernel.
    void SendDirectManipInfo( const mdmCDirectManipInfo &info )
    { m_directManipProxy.SendDirectManipInfo( info ); }

    // Sends a synchronous direct manipulation message to the Kernel; returns
    // true if the sent information is used by the Kernel.
    bool SendSyncDirectManipInfo( const mdmCDirectManipInfo &info )
    { return m_directManipProxy.SendSyncDirectManipInfo( info ); }

    // Enables the object-action selection and preselection.
    void EnableOASelection( bool notifyKernel = true );

    // Disables the object-action selection and preselection.
    void DisableOASelection( bool notifyKernel = true );

    // Returns true if the object-action selection is enabled.
    bool IsOASelectionEnabled() const { return m_oaSelectionEnabled; }

    // Suspends the object-action selection and preselection.
    void SuspendOASelection();

    // Resumes the object-action selection and preselection.
    void ResumeOASelection();

    // Returns true if the object-action selection is suspended
    bool IsOASelectionSuspended() const { return m_oaSelectionSuspended; }

    // Enables the object-action preselection.
    void EnableOAPreselection( bool notifyKernel = true );

    // Disables the object-action preselection.
    void DisableOAPreselection( bool notifyKernel = true );

    // Returns true if the object-action preselection is enabled.
    bool IsOAPreselectionEnabled() const { return m_oaPreselectionEnabled; }

    // Enables the object-action drag.
    void EnableOADrag( bool notifyKernel = true );

    // Disables the object-action drag.
    void DisableOADrag( bool notifyKernel = true );

    // Returns true if the object-action drag is enabled.
    bool IsOADragEnabled() const { return m_oaDragEnabled; }

    // Enables the rubber band selection.
    void EnableRubberBand( bool notifyKernel = true );

    // Disables the rubber band selection.
    void DisableRubberBand( bool notifyKernel = true );

    // Returns true if the rubber band election is enabled.
    bool IsRubberBandEnabled() const { return m_rubberBandEnabled; }

    // Changes the filter for object-action selection.
    void ChangeOASelectionFilter( const sesCPickGC *filter );

    // Changes the specified selection option for object-action selection.
    void ChangeOASelectionOption( int optionType, int optionValue );

    // Clears all object-action selections.
    void ClearOASelections();

    // Methods for handling messages sent by the Kernel.
    virtual int HandleEnableOASelection( const void * );
    virtual int HandleEnableOAPreselection( const void * );
    virtual int HandleEnableOADrag( const void * );
    virtual int HandleEnableRubberBand( const void * );

private:

    // Constructor.
    oslGSelectionManagerRole();

    // Returns the message proxy.
    oslGKerClient * GetMessageProxy();

    // Installs the manipulator if necessary.
    void InstallManipulator();

    // Data members.
    oslGKerClient *m_messageProxy; // 56, 7
    mdmGManipulator *m_manipulator; // 64, 8
    oslGDirectManipulationProxy m_directManipProxy; // 72
    oslGDirectManipClientList m_priorityDMClients; // 128
    oslGDirectManipClientList m_regularDMClients; // 160
    oslGDMReplyHandlerList m_dmReplyHandlers; // 192
    oslGSelectionDMClient m_selectionDMC; // 224
    bool m_oaSelectionEnabled; // 256
    bool m_oaSelectionSuspended; // 257
    bool m_oaPreselectionEnabled; // 258
    bool m_oaDragEnabled; // 259
    bool m_rubberBandEnabled; // 260
};


#endif  // #ifdef oslGSelectionManagerRole_h
