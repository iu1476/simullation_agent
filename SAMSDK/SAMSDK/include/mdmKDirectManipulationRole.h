/* -*- mode: c++ -*- */
#ifndef mdmKDirectManipulationRole_h
#define mdmKDirectManipulationRole_h


// Begin local includes

#include <mdmKKerServerBase.h>
#include <omiSingleton.h>

#include <mdmKGuiClientBase.h>

#include <mdmCDirectManipInfo.h>


// Forward declarations

class mdmKDirectManipulationClient;
class omuPrimTuple;


// Class definition

class mdmKDirectManipulationRole : public mdmKKerServerBase,
    public omiSingleton<mdmKDirectManipulationRole>
{
    friend class omiSingleton<mdmKDirectManipulationRole>;

private:

    class mdmKGuiClient : public mdmKGuiClientBase
    {
    public:
        mdmKGuiClient();
        ~mdmKGuiClient();
    private:
        mdmKGuiClient(const mdmKGuiClient&);
        mdmKGuiClient& operator=(const mdmKGuiClient&);
    };

    friend class mdmKGuiClient;

public:

    // Destructor.
    ~mdmKDirectManipulationRole();

    // Initializes the role.
    void Initialize();

    // Sets the direct manipulation client.
    void SetClient(mdmKDirectManipulationClient* client)
    {
        m_dmClient = client;
    }

    // Sets the custom data to be sent with the reply message responding to the
    // synchronous direct manipulation message being processed.  The data are
    // not copied; therefore, the client that sets the data must keep the data
    // valid until the reply message is sent.  Once the reply message is sent,
    // the data will be reset; therefore, the client needs to set the data for
    // each synchronous direct manipulation message.
    void SetReplyMessageData(const omuPrimTuple& replyData)
    {
        m_replyData = &replyData;
    }

    // Returns the custom data to be sent with the reply message responding to
    // the synchronous direct manipulation message being processed; returns 0
    // if no data are set.
    const omuPrimTuple* GetReplyMessageData() const { return m_replyData; }

    // Methods for handling messages sent by the GUI.
    int HandleMmgRendererReady(const void*);
    int HandleDirectManipulation(const void*);
    int HandleDirectManipulationRequest(const void*);

protected:

    // Passes the mouse information to the direct manipulation client.
    void ThrottleTrigger(
        bool sendReply              // true to send a reply message to the GUI.
    );

private:

    // Constructor.
    mdmKDirectManipulationRole();

    // Returns the message proxy.
    mdmKGuiClient* getMessageProxy();

    // Data members.
    mdmKGuiClient* m_messageProxy;     // 56, 7 Message proxy.
    mdmKDirectManipulationClient* m_dmClient; // 64, 8 Direct manipulation client.
    bool m_rendererReady;               // 72, true if the role is ready to precess next direct manipulation information.
    bool m_dmInfoRecd;                  // 73, true if new direct manipulation information was received.
    mdmCDirectManipInfo m_lastDmInfo;  // 80, Last direct manipulation information received.
    const omuPrimTuple* m_replyData;   // 368, 46 Data to be sent with the reply message.
};

#endif  // #ifdef mdmKDirectManipulationRole_h