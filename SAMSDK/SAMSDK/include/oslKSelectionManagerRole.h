/* -*- mode: c++ -*- */
#ifndef oslKSelectionManagerRole_h
#define oslKSelectionManagerRole_h


// Begin Local Includes

#include <omiSingleton.h>
#include <oslKKerServerBase.h>

#include <oslKGuiClientBase.h>

#include <oslKDirectManipulationProxy.h>
#include <oslKDirectManipClientList.h>
#include <oslKSelectionDMClient.h>
#include <oslKViewportSelector.h>
#include <sesCPickGC.h>


// Forward declarations

class mdmCDirectManipInfo;
class mdmCRubberBandInfo;
class oslKDirectManipulationClient;


// Class definition

class oslKSelectionManagerRole
    :   public oslKKerServerBase,
        public omiSingleton<oslKSelectionManagerRole>
{
    friend class omiSingleton<oslKSelectionManagerRole>;
    friend class oslKDirectManipulationProxy;

private:

    class oslKGuiClient : public oslKGuiClientBase
    {
    public:
        oslKGuiClient();
        ~oslKGuiClient();
    private:
        oslKGuiClient(const oslKGuiClient&);
        oslKGuiClient& operator=(const oslKGuiClient&);
    };

    friend class oslKGuiClient;

public:

    // Destructor.
    ~oslKSelectionManagerRole();

    // Initializes the role.
    void Initialize();

    // Registers the given direct manipulation client as one of the priority
    // clients that will always receive direct manipulation information first.
    void RegisterPriorityClient(oslKDirectManipulationClient& client);

    // Unregisters the given direct manipulation client from the priority
    // client list.
    void UnregisterPriorityClient(oslKDirectManipulationClient& client);

    // Registers the given direct manipulation client as one of the overriding
    // clients that will receive direct manipulation information when the
    // priority clients do not stop the dispatching of the information.
    void RegisterOverridingClient(oslKDirectManipulationClient& client);

    // Unregisters the given direct manipulation client from the overriding
    // client list.
    void UnregisterOverridingClient(oslKDirectManipulationClient& client);

    // Unregisters all overriding direct manipulation clients.
    void UnregisterAllOverridingClients();

    // Registers the given direct manipulation client as one of the regular
    // clients that will receive direct manipulation information when the
    // priority clients do not stop the dispatching of the information and when
    // there are no overriding clients.
    void RegisterRegularClient(oslKDirectManipulationClient& client);

    // Unregisters the given direct manipulation client from the regular client
    // list.
    void UnregisterRegularClient(oslKDirectManipulationClient& client);

    // Unregisters all regular direct manipulation clients.
    void UnregisterAllRegularClients();

    // Sets the custom data to be sent with the reply message responding to the
    // synchronous direct manipulation message being processed.
    void SetDMReplyMessageData(const omuPrimTuple& customData)
    {
        m_directManipProxy.SetReplyMessageData(customData);
    }

    // Returns the current selection options.
    const sesCPickGC& GetCurrentSelectionOptions() const { return m_pickGC; }

    // Sets the current selection options.
    void SetCurrentSelectionOptions(const sesCPickGC& pickGC)
    {
        m_pickGC = pickGC;
    }

    // Returns the user-specified pick filter.
    const sesCPickGC* GetUserPickFilter() const { return m_userPickGC; }

    // Returns the rubber band information.
    mdmCRubberBandInfo* GetRubberBandInfo()
    {
        return m_selectionDMC.GetRubberBandInfo();
    }

    // Replaces the rubber band information with the given one.
    void SetRubberBandInfo(const mdmCRubberBandInfo* info)
    {
        m_selectionDMC.SetRubberBandInfo(info);
    }

    // Returns the viewport selector.
    oslKViewportSelector& GetViewportSelector()
    {
        return m_viewportSelector;
    }

    // Enables the object-action selection and preselection.
    void EnableOASelection(bool notifyGUI = true);

    // Disables the object-action selection and preselection.
    void DisableOASelection(bool notifyGUI = true);

    // Returns true if the object-action selection is enabled.
    bool IsOASelectionEnabled() const { return m_oaSelectionEnabled; }

    // Enables the object-action preselection.
    void EnableOAPreselection(bool notifyGUI = true);

    // Disables the object-action preselection.
    void DisableOAPreselection(bool notifyGUI = true);

    // Returns true if the object-action preselection is enabled.
    bool IsOAPreselectionEnabled() const { return m_oaPreselectionEnabled; }

    // Enables the object-action drag.
    void EnableOADrag(bool notifyGUI = true);

    // Disables the object-action drag.
    void DisableOADrag(bool notifyGUI = true);

    // Returns true if the object-action drag is enabled.
    bool IsOADragEnabled() const { return m_oaDragEnabled; }

    // Enables the rubber band selection.
    void EnableRubberBand(bool notifyGUI = true);

    // Disables the rubber band selection.
    void DisableRubberBand(bool notifyGUI = true);

    // Returns true if the rubber band election is enabled.
    bool IsRubberBandEnabled() const { return m_rubberBandEnabled; }

    // Highlights all object-action selections.
    void HighlightOASelections();

    // Dehighlights all object-action selections.
    void DehighlightOASelections();

    // Clears all object-action selections.
    void ClearOASelections();

    // Methods for handling messages sent by the GUI.
    virtual int HandleEnableOASelection(const void*);
    virtual int HandleEnableOAPreselection(const void*);
    virtual int HandleEnableOADrag(const void*);
    virtual int HandleEnableRubberBand(const void*);
    virtual int HandleChangeOASelectionFilter(const void*);
    virtual int HandleChangeOASelectionOption(const void*);
    virtual int HandleClearOASelections(const void*);

private:

    // Constructor.
    oslKSelectionManagerRole();

    // Processes the direct manipulation messages sent by the GUI.
    bool ProcessDirectManipulation(const mdmCDirectManipInfo& data);

    // Returns the message proxy.
    oslKGuiClient* GetMessageProxy();

    // Data members.
    oslKGuiClient* m_messageProxy; // 64, 8
    oslKDirectManipulationProxy m_directManipProxy; // 72, 9
    oslKDirectManipClientList m_priorityDMClients; // 80
    oslKDirectManipClientList m_overridingDMClients; // 112
    oslKDirectManipClientList m_regularDMClients; // 144
    oslKSelectionDMClient m_selectionDMC; // 176
    oslKViewportSelector m_viewportSelector; // 208
    sesCPickGC m_pickGC; // 240
    sesCPickGC* m_userPickGC; // 856, 107
    bool m_oaSelectionEnabled; // 864
    bool m_oaPreselectionEnabled; // 865
    bool m_oaDragEnabled; // 866
    bool m_rubberBandEnabled; // 867
};


#endif  // #ifdef oslKSelectionManagerRole_h