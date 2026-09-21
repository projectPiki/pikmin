#ifndef _PSU_LINKLIST_H
#define _PSU_LINKLIST_H

#include "types.h"

class PSUPtrList;
class PSUPtrLink;

/**
 * @brief Ancestor of JSupport's `JSUPtrList`
 */
class PSUPtrLink {
	friend class PSUPtrList;

protected:
	PSUPtrLink(void*);
	~PSUPtrLink();

	void* mObject;     // _00
	PSUPtrList* mList; // _04, aka the "parent" or "supervisor" of this list node.
	PSUPtrLink* mPrev; // _08
	PSUPtrLink* mNext; // _0C
};

/**
 * @brief Ancestor of JSupport's `JSUPtrList`
 */
class PSUPtrList {
	friend class PSUPtrLink;

protected:
	PSUPtrList() { initiate(); }
	PSUPtrList(bool); // unused/inlined
	~PSUPtrList();

	void initiate();

	PSUPtrLink* getFirstLink() const { return mHead; }
	PSUPtrLink* getLastLink() const { return mTail; }
	u32 getNumLinks() const { return mLinkCount; }

	PSUPtrLink* getNthLink(u32) const;

	bool append(PSUPtrLink*);
	bool remove(PSUPtrLink*);
	bool prepend(PSUPtrLink*);
	bool insert(PSUPtrLink*, PSUPtrLink*);

private:
	void setFirst(PSUPtrLink*);

	PSUPtrLink* mHead; // _00
	PSUPtrLink* mTail; // _04
	u32 mLinkCount;    // _08
};

/**
 * @brief Ancestor of JSupport's `JSULink`
 */
template <typename T>
class PSULink : public PSUPtrLink {
public:
	PSULink(T* object)
	    : PSUPtrLink(static_cast<void*>(object))
	{
	}
	~PSULink() { } // unused/inlined

	// no DLL inlines.

	// _00-_10 = PSUPtrLink
};

/**
 * @brief Ancestor of JSupport's `JSUList`
 */
template <typename T>
class PSUList : public PSUPtrList {
public:
	PSUList() { }
	~PSUList() { } // unused/inlined

	// only DLL inlines:
	bool append(PSULink<T>* link) { return PSUPtrList::append(link); }
	bool remove(PSULink<T>* link) { return PSUPtrList::remove(link); }

	// Fabricated (based on context and Wind Waker's `JSUList`)
	bool prepend(PSULink<T>* link) { return PSUPtrList::prepend(link); }
	bool insert(PSULink<T>* before, PSULink<T>* link) { return PSUPtrList::insert(before, link); }

	// More fabricated member functions
	PSULink<T>* getFirst() const { return static_cast<PSULink<T>*>(getFirstLink()); }
	PSULink<T>* getLast() const { return static_cast<PSULink<T>*>(getLastLink()); }
	PSULink<T>* getNth(u32 n) const { return static_cast<PSULink<T>*>(getNthLink(n)); }
	PSULink<T>* getEnd() const { return nullptr; }

	// _00-_0C = PSUPtrList
};

#endif
