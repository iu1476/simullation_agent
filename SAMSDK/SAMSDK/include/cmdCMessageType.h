/* -*- mode: c++ -*- */
#ifndef cmdCMessageType_h
#define cmdCMessageType_h

// Includes

// Begin local includes
#include <omuPrimTuple.h>
#include <typTypeTag.h>
#include <clsUid.h>

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
//
//
enum cmdCMessageGroupIdEnum
{
    cmdC_VIS_FACILITY_GROUP,
    cmdC_ODI_FACILITY_GROUP,
    cmdC_XYP_FACILITY_GROUP,
    cmdC_DGT_FACILITY_GROUP,
    cmdC_CNV_FACILITY_GROUP,
    cmdC_PRB_FACILITY_GROUP,
    cmdC_ODP_FACILITY_GROUP
};

enum cmdCPostingTypeEnum
{
    cmdC_NO_DIALOG,
    cmdC_WARNING_DIALOG_POSTING,
    cmdC_DISMISSABLE_WARNING_DIALOG_POSTING,
    cmdC_ITEM_LIST_WARNING_DIALOG_POSTING,
    cmdC_TEXT_FEEDBACK,
    cmdC_PERCENT_FEEDBACK,
    cmdC_COUNT_FEEDBACK

};

class cmdCMessageType
{
    // Member Functions:
public:

    cmdCMessageType(cmdCMessageGroupIdEnum,
        cmdCPostingTypeEnum,
        omuPrimTuple&);
    cmdCMessageType(const cmdCMessageType&);

    cmdCPostingTypeEnum GetPostingType()const { return postingType; };
    cmdCMessageGroupIdEnum GetGroupId()const { return groupId; };
    const omuPrimTuple& GetArgs() const { return args; };

    virtual QString GenStr()const = 0;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    bool IsA(typTypeTag) const;
    // Data member:
private:
    cmdCMessageGroupIdEnum     groupId;
    cmdCPostingTypeEnum        postingType;
    omuPrimTuple               args;
public:
    // Messaging/Database interface
    cmdCMessageType(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};

#endif