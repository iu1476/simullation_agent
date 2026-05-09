#ifndef romWIPInterface_h
#define romWIPInterface_h

// Begin local includes

class romWIPInterface
{
public:
    romWIPInterface() {};
    virtual ~romWIPInterface();

    virtual void Start() = 0;
    virtual void End() = 0;
};


#endif  // #ifndef romWIPInterface_h