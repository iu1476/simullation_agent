/* -*- mode: c++ -*- */
#ifndef sesGSessionRole_h
#define sesGSessionRole_h

//
// Includes
//

// Begin local includes

#include <sesGKerClntBase.h>
#include <sesGGuiSrvrBase.h>
#include <QString>

//
//  forward decs
//

//
// Class definition
//

class sesGSessionRole : public sesGGuiSrvrBase
{

public:
    // Public Interface to find the singleton instance of this Role
    static sesGSessionRole* Instance();
    // Constructor and destructor:

    ~sesGSessionRole();

private:

    // Copy constructor and operators with no definitions:
    sesGSessionRole(const sesGSessionRole&);
    sesGSessionRole& operator=(const sesGSessionRole&);
    int operator==(const sesGSessionRole&) const;
    int operator!=(const sesGSessionRole&) const;

public:

    // Interface for initialization:

    void Initialize();
    // Interface for sending messages to the Session/Job processes:

    void QuitSession(int exitstatus, bool sendMsg = true);

    void SetReplayMode(bool);


    void SetReplayType(int);


    void SetModelName(const QString&);


    QString GetRecFileName() const { return recName; }

    static void Finalize();

    // Methods for messages:
    virtual int RecNameChange(const  void*);


private:

    // Static members:
    static sesGSessionRole* theInstance;  // singleton
    sesGSessionRole();

    // Member:

    class sesGJobClient : public sesGKerClntBase
    {
    public:

        // constructor/destructor
        sesGJobClient();

        ~sesGJobClient();

    private:

        // copy and assignment not provided

        // explicitly not provided
        sesGJobClient(const sesGJobClient&);                               

        // explicitly not provided
        sesGJobClient& operator=(const sesGJobClient&);                              

    };

    sesGJobClient* proxy; // 48, 6
    QString recName;    // 56, 7; 64, 8 un-named  recover file sent from kernel
};


#endif  // #ifdef sesGSessionRole_h