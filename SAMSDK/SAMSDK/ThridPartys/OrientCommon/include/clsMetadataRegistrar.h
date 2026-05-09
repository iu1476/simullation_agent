#ifndef clsMetadataRegistrar_h
#define clsMetadataRegistrar_h
// Begin local includes
#include <clsClassRegistrar.h>
#include <omiSingleton.h>
#include <cowList.h>
// End local includes

enum {
    cls_REG_MDB = 0x00000001,  ///< Register in mdb registrar
    cls_REG_IPC = 0x00000002,  ///< register in ipc registrar
    cls_REG_ODB = 0x00000004   ///< Register in odb registrar
};
// ************************************************************************************************

// Function to initialize metadata in a registrar
typedef void (*typInitMD)(clsClassRegistrar& reg);

#define CLSINIT_METADATA(CLASS)                                        \
    clsMetadataRegistrar::Instance().initClassMetadata(&CLASS::InitializeMetadata,cls_REG_MDB|cls_REG_IPC); \

#define CLSINIT_METADATA_NON_PERSISTENT(CLASS)                         \
    clsMetadataRegistrar::Instance().initClassMetadata(&CLASS::InitializeMetadata,cls_REG_IPC)

#define CLSINIT_CLASS_METADATA(CLASS,W)                         \
     struct CLASS ## _Where {                                    \
         enum {                                                  \
             MDB = 0x00000001,                                   \
             IPC = 0x00000002,                                   \
             ODB = 0x00000004                                    \
         };                                                      \
         enum {                                                  \
             WHERE = W                                           \
         };                                                      \
     };                                                          \
     clsMetadataRegistrar::Instance().initClassMetadata(        \
         &CLASS::InitializeMetadata, CLASS ## _Where::WHERE )  


COWLIST_DECL(typInitMD, clsListInitMD);


class clsMetadataRegistrar : public omiSingleton<clsMetadataRegistrar>
{
    friend class omiSingleton<clsMetadataRegistrar>;

public:
    ~clsMetadataRegistrar();

    clsClassRegistrar& getRegMdb() { return m_RegMdb; }
    clsClassRegistrar& getRegNonPersistent() { return m_RegNonPersistent; }

    void initMetadata(clsClassRegistrar* reg, uint where) const;

    void initClassMetadata(typInitMD initFunc, uint where);

private:
    clsMetadataRegistrar();

    clsClassRegistrar m_RegMdb; // 0, 0
    clsClassRegistrar m_RegOdb; // 80
    clsClassRegistrar m_RegNonPersistent; // 160
    clsListInitMD m_InitMdbMD; // 240, 60;
    clsListInitMD m_InitOdbMD; // 272, 68;
};

#endif