/* -*- mode: c++ -*- */
#ifndef omuPathString_h
#define omuPathString_h

//
// Begin Local Includes
//
#include <cowListString.h>


class omuPathString
{
public:
    // The constructors do NOT take query style paths
    omuPathString();
    omuPathString(const QString& path);
    omuPathString(const cowListString& pathList);

    const cowListString& GetPathAsList() const;
    cowListString GetPathAsDottedList() const;

    QString AsString() const; // as Python path
    QString AsDottedString() const; // as query path
    QString AsGenericString() const; // mdb.models[name] etc

    // print as a Python path
    operator QString() const { return AsString(); }

    // true if starts with mdb, session or openOdb
    bool InObjectModel() const;

private:
    mutable cowListString m_pathAsList; // 0
    mutable QString m_path; // 32, 4; 40, 5
    mutable bool m_pathAsListSet; // 48
    mutable bool m_pathSet; // 49

    // An orphan array may contain slice+slice etc. The following is set if
    //     repr contains more than one path, or is a tuple, or default repr.
    mutable bool m_badlyFormed; // 50
};

#endif  // #ifdef omuPathString_h