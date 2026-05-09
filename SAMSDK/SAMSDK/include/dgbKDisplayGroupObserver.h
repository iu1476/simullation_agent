/* -*- mode: c++ -*- */
#ifndef dgbKDisplayGroupObserver_h
#define dgbKDisplayGroupObserver_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <QString>

//
// SECTION: Forward Declarations
//
class dgbKDisplayGroupSubject;
class dgbKDisplayGroup;

//
// SECTION: Class definition
//

class dgbKDisplayGroupObserver
{
public:
    virtual ~dgbKDisplayGroupObserver();

    virtual void UpdateObserverProcessAll() = 0;
    virtual void UpdateObserverProcessTop() = 0;

    virtual QString ObserverName() = 0;

    virtual void NotifyObserverDGDeleted() = 0;
    virtual void NotifyObserverDGRenamed() = 0;

    void SetSubject(dgbKDisplayGroupSubject* subject);
    dgbKDisplayGroupSubject* GetDGSubject() const { return _subject; }

    void DetachObserver();
    const QString& SubjectName() const;

protected:
    dgbKDisplayGroupObserver();

private:
    dgbKDisplayGroupObserver(const dgbKDisplayGroupObserver& copy);

    dgbKDisplayGroupSubject* _subject; // 8, 1
};

#endif  // #ifdef dgbKDisplayGroupObserver_h