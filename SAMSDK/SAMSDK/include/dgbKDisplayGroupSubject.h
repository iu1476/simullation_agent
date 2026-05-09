/* -*- mode: c++ -*- */
#ifndef dgbKDisplayGroupSubject_h
#define dgbKDisplayGroupSubject_h

//
// Begin Local Includes
//
#include <cowList.h>
#include <cowListString.h>

//
// SECTION: Forward Declarations
//

class dgbKDisplayGroupObserver;

typedef dgbKDisplayGroupObserver* dgbKDisplayGroupObserverPtr;
COWLIST_ITER_DECL(dgbKDisplayGroupObserverPtr, dgbKDisplayGroupObserverList);

//
// SECTION: Class definition
//

class dgbKDisplayGroupSubject
{
public:

    // Add/remove observers. Return code indicates success/failure.
    bool AddObserver(dgbKDisplayGroupObserver* observer);

    void UnregisterObserver(dgbKDisplayGroupObserver* observer);

    void DetachAllObservers();

    void TransferInsertObservers(dgbKDisplayGroupSubject* copy);

    void UpdateObserversProcessAll();
    void UpdateObserversProcessTop();

    void NotifyObserversDGRenamed();

    bool IsObserver(const dgbKDisplayGroupObserver* observer);

    int NumObservers() const { return observerList.Length(); }

protected:
    dgbKDisplayGroupSubject();
    virtual ~dgbKDisplayGroupSubject();

    cowListString ObserverListNames() const;
    void NotifyObserversDGDeleted();

    // List of toolset observers
    dgbKDisplayGroupObserverList observerList;

private:
    dgbKDisplayGroupSubject(const dgbKDisplayGroupSubject& copy);
    const dgbKDisplayGroupSubject& operator=(const dgbKDisplayGroupSubject&);

    bool  operator==(const dgbKDisplayGroupSubject&);
    bool  operator!=(const dgbKDisplayGroupSubject&);
};

#endif  // #ifdef dgbKDisplayGroupSubject_h