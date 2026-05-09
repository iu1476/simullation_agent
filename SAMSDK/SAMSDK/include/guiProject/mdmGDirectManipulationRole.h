/* -*- mode: c++ -*- */
#ifndef mdmGDirectManipulationRole_h
#define mdmGDirectManipulationRole_h


// Begin local includes

#include <omiSingleton.h>
#include <mdmGGuiServerBase.h>
#include <mdmGKerClientBase.h>


// Forward declarations

class mdmCDirectManipInfo;
class mdmGDirectManipulationClient;


// Class definition

class mdmGDirectManipulationRole
    :   public mdmGGuiServerBase,
        public omiSingleton<mdmGDirectManipulationRole>
{
    friend class omiSingleton<mdmGDirectManipulationRole>;

private:

    class mdmGKerClient : public mdmGKerClientBase
    {
    public:
        mdmGKerClient();
        ~mdmGKerClient();
    private:
        mdmGKerClient(const mdmGKerClient&);
        mdmGKerClient& operator=(const mdmGKerClient&);

        virtual int HandleDirectManipulationReply(const void*);
    };

    friend class mdmGKerClient;

public:

    // Destructor.
    ~mdmGDirectManipulationRole();

    // Initializes the role.
    void Initialize();

    // Sets the direct manipulation client.
    void SetClient(mdmGDirectManipulationClient* client)
    {
        m_dmClient = client;
    }

    // Sends direct manipulation information to the Kernel.
    void DirectManipulation(
        const mdmCDirectManipInfo*,   // Direct manipulation information.
        bool = false                    // true to send a synchronous message.
    );

    // Method for handling messages sent by the Kernel.
    int HandleRendererReady(const void*);

private:
    
    // Constructor.
    mdmGDirectManipulationRole();

    // Returns the message proxy.
    mdmGKerClient* getMessageProxy();

    // Data members.
    mdmGKerClient* m_messageProxy;            // 56, 7 Message proxy.
    mdmGDirectManipulationClient* m_dmClient; // 64, 8 Direct manipulation client.
};

#endif  // #ifdef mdmGDirectManipulationRole_h