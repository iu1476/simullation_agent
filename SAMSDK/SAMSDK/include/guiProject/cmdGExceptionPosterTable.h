/* -*- mode: c++ -*- */
#ifndef cmdGExceptionPosterTable_h
#define cmdGExceptionPosterTable_h

// Includes
// 
// System includes
#include <QObject>

// Begin local includes
#include <cowMap.h>
#include <cmdGExceptionPoster.h>
#include <nexException.h>
#include <omiSingleton.h>

typedef cmdGExceptionPoster* ExceptionPosterPtr;
COWMAP_ITER_DECL(typTypeTag, ExceptionPosterPtr, cmdGExceptionPosterMap);

class cmdGExceptionPosterTable :
    public QObject,
    public omiSingleton<cmdGExceptionPosterTable>
{
    Q_OBJECT

public slots:
    void onCmdPostException();

public:
    // 
    // register a mapping between an exception object pointer
    // and a exception poster pointer
    // 
    void Register(const typTypeTag&, const ExceptionPosterPtr&);

    // 
    // unregister a mapping between an exception object pointer
    // and a exception poster pointer returning the used 
    // exception poster pointer
    // 
    ExceptionPosterPtr Unregister(const typTypeTag&);

    //
    // Find appropriate exception poster object and request to
    // post exception message.
    // 

    //
    // Find appropriate exception poster object and request to
    // post exception message.
    // 
    void postExceptionMessage(
        const nexException& exc,
        QWidget* parent = 0
    );


    void RegisterPostExceptionMessage();
    // 
    // There is a static mapping table defined by this class, it must
    // be initialize and finalized through the facility's initialize and
    // finalize function.
    //
    static void Finalize();

private:
    cmdGExceptionPosterTable();
    cmdGExceptionPosterTable(const cmdGExceptionPosterTable&);

    cmdGExceptionPosterTable& operator=(const cmdGExceptionPosterTable&);

    // Data member:
private:

    friend class omiSingleton<cmdGExceptionPosterTable>;
    cmdGExceptionPosterMap map;
};

#endif