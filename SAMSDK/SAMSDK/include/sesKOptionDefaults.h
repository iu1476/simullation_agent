// -*- Mode: C++ -*-
#ifndef sesKOptionDefaults_h
#define sesKOptionDefaults_h

// Begin local includes
#include <omuPrimStrDictionary.h>
#include <cowListString.h>
#include <cowList.h>

class sesKOptionDefaults;

typedef sesKOptionDefaults* sesKOptionDefaultsP;
COWLIST_ITER_DECL(sesKOptionDefaultsP, sesKListOptionDefaults);


class sesKOptionDefaults
{
public:

    // Objects of this class that are allocated via operator new are
    // automatically deleted within the Finalize method. Derivatives
    // of this class must not declare any data members!
    void* operator new(size_t);
    static void Finalize();

    // Constructor.
    sesKOptionDefaults(
        const QString& target, // dot '.' separated path, viewports[$] for the current viewport
        const QString& source = QString(), // dot '.' separated path, viewports[$] for the current viewport
                                                 // or an empty string for deprecated objects
        const char* const* excludedMembers = NULL,   // NULL-terminated array of strings
        const char* const* members = NULL            // NULL-terminated array of strings
    );

    // Returns the path to the target object.
    const QString& getTarget() const;

    // Returns the path to the source object.
    const QString& getSource() const;

    // Retrieves option values from the source object.
    void getValues(omuPrimStrDictionary* values);

    // Applies option values to the target object.
    void setValues(const omuPrimStrDictionary& values, bool* needsUpgrade = NULL);

    // Returns true if the target object is off viewport. The option cannot be
    // applied until the first viewport has been created.
    bool targetOffViewport() const;

protected:

    // Retrieves an interface object for the given path, or NULL if not found.
    omuInterfaceObj* getObject(const QString& path);

    // Retrieves a child interface object.
    virtual omuInterfaceObj* getChild(
        omuInterfaceObj* parent,       // one of the parents
        const cowListString& path,     // full path to the member
        int index                       // (index of parent in path) + 1
    );

    // Retrieves a list of members that will be considered for persistence.
    cowListString getMembers(
        omuInterfaceObj* object
    ) const;

private:

    QString m_target;
    QString m_source;
    cowListString m_excluded;
    cowListString m_members;
    bool m_applied;
};

#endif