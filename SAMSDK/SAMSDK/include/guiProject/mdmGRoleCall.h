#ifndef mdmGRoleCall_h
#define mdmGRoleCall_h
//
// Forward declarations
//
class cnvGCanvasRole;

//
// Class definition
//
class mdmGRoleCall 
{
public:
    static void Initialize(cnvGCanvasRole*);
    static void Finalize();
    static cnvGCanvasRole *GetCanvasRole() { return canvasRole; }
private:
    static cnvGCanvasRole *canvasRole;
};

#endif