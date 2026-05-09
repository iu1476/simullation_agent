/*   -*- mode: c++ -*-   */
#ifndef omuTypeErrorException_h
#define omuTypeErrorException_h

// Begin local includes

#include <QString>
#include <nexCmdException.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// TypeError base class

class omuTypeErrorException : public nexCommandException
{
public:

    omuTypeErrorException()
    { }

    virtual ~omuTypeErrorException();

    virtual void Propagate() const = 0;
    virtual nexException* Copy() const = 0;

    virtual QString JournalMessage() const = 0;

    // provided for derivations
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    omuTypeErrorException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


// GenericTypeError

class omuGenericTypeErrorException : public omuTypeErrorException
{
public:
    omuGenericTypeErrorException() {}

    virtual ~omuGenericTypeErrorException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    virtual QString JournalMessage() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    omuGenericTypeErrorException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};



// KeywordTypeError

class omuKeywordTypeErrorException : public omuTypeErrorException
{
private:
    QString             m_Keyword;
    QString             m_Expecting;
    QString             m_Found;
    QString             m_NestingStr;

public:

    omuKeywordTypeErrorException(const QString& Keyword,
        const QString& Expecting,
        const QString& Found,
        const QString& NestingStr = "")
        : m_Keyword(Keyword),
        m_Expecting(Expecting), m_Found(Found),
        m_NestingStr(NestingStr)
    { }

    virtual ~omuKeywordTypeErrorException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString         Keyword() const { return m_Keyword; }
    QString         Expecting() const { return m_Expecting; }
    QString         Found() const { return m_Found; }
    QString         NestingStr() const { return m_NestingStr; }

    virtual QString JournalMessage() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    omuKeywordTypeErrorException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


// ArgTypeError

class omuArgTypeErrorException : public omuTypeErrorException
{
private:
    int                    m_ArgNum;
    QString             m_Expecting;
    QString             m_Found;
    QString             m_NestingStr;

public:

    omuArgTypeErrorException(int ArgNum,
        const QString& Expecting,
        const QString& Found,
        const QString& NestingStr = "")
        : m_ArgNum(ArgNum),
        m_Expecting(Expecting), m_Found(Found),
        m_NestingStr(NestingStr)
    { }

    virtual ~omuArgTypeErrorException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    int                ArgNum() const { return m_ArgNum; }
    QString         Expecting() const { return m_Expecting; }
    QString         Found() const { return m_Found; }
    QString         NestingStr() const { return m_NestingStr; }

    virtual QString JournalMessage() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    omuArgTypeErrorException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

// ArgNumberError

class omuArgNumberErrorException : public omuTypeErrorException
{
private:
    int             m_Expecting;
    int             m_Found;
    QString      m_NestingStr;

public:

    omuArgNumberErrorException(int Expecting, int Found,
        QString NestingStr = "")
        : m_Expecting(Expecting), m_Found(Found), m_NestingStr(NestingStr)
    { }

    virtual ~omuArgNumberErrorException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    int         Expecting() const { return m_Expecting; }
    int         Found() const { return m_Found; }
    QString  NestingStr() const { return m_NestingStr; }

    virtual QString JournalMessage() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    omuArgNumberErrorException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

// KeywordError

class omuKeywordErrorException : public omuTypeErrorException
{
private:
    QString             m_Keyword;
    QString             m_NestingStr;

public:

    omuKeywordErrorException(const QString& Keyword, QString NestingStr = "")
        : m_Keyword(Keyword), m_NestingStr(NestingStr)
    { }

    virtual ~omuKeywordErrorException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString         Keyword() const { return m_Keyword; }
    QString         NestingStr() const { return m_NestingStr; }

    virtual QString JournalMessage() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
public:

    // Messaging/Database interface
    omuKeywordErrorException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif /* omuTypeErrorException_h */