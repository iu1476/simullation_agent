/* -*- mode: c++ -*- */
#ifndef odbSequenceFrame_h
#define odbSequenceFrame_h

// Begin local includes
#include <odbFrame.h>
#include <cowList.h>
// End local includes

// Forward Declarations
class ddbStep;
COWCOW_DECL(ddbStep);
class ddbAssembly;
COWARRAYCOW_DECL(ddbAssembly);

class odbSequenceFrame 
{
public:
	int size() const;
	odbFrame& get(int frameNo) const;
	const odbFrame& constGet(int frameNo) const;
	odbFrame& operator[](int frameNo) const;
	void release(int frameNo) const;
	void release() const;

public: // Undocumented and Unsupported
	odbSequenceFrame(const ddbStep& step, const ddbAssembly& rootAssy, odbEnum::odbDomainEnum domain, const odbStep& parent);
	odbSequenceFrame();
	odbSequenceFrame(const odbSequenceFrame& seqFrame);
	~odbSequenceFrame();
	void append(const odbFrame& frame);
	bool remove(int frameNo);

private:
	ddbStepCOW                 m_step;   // 8
	ddbAssemblyCOW             m_rootAssy;// 16
	odbEnum::odbDomainEnum m_domain;//32   
	odbStepCOW m_parent;//40
	cowMapInt2FrameCOW m_frameMap; //72

};

#endif // #ifndef odbSequenceFrame_h
