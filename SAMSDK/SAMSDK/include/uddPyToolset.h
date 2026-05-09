/* -*- mode: c++ -*- */
#ifndef uddPyToolset_h
#define uddPyToolset_h

// Begin local includes
#include <omiSingleton.h>

// Forward Declarations
class uddPyToolsetClient;

// Class declaration
class uddPyToolset : public omiSingleton<uddPyToolset>
{
    friend class omiSingleton<uddPyToolset>;
    uddPyToolset();

public:
    ~uddPyToolset();

    uddPyToolsetClient* GetClient() { return m_client; }
    void SetClient(uddPyToolsetClient* c);
    void ResetClient();

    static void activate();
    static void deactivate();
    static int activeStatus();

private:
    uddPyToolsetClient* m_client;

    static int m_active;
};

#endif