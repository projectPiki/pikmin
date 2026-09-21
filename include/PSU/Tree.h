#ifndef _PSU_TREE_H
#define _PSU_TREE_H

#include "PSU/LinkList.h"
#include "types.h"

/**
 * @brief Ancestor of JSupport's `JSUTree`
 *
 * @note Size: 0x1C.
 */
template <typename T>
class PSUTree : public PSUList<T>, public PSULink<T> {
public:
	PSUTree(T* owner)
	    : PSUList<T>()
	    , PSULink<T>(owner)
	{
	}
	~PSUTree() { }

	PSUTree<T>* getFirstChild() const { return static_cast<PSUTree<T>*>(PSUList<T>::getFirstLink()); }
	PSUTree<T>* getLastChild() const { return static_cast<PSUTree<T>*>(PSUList<T>::getLastLink()); } // Fabricated
	PSUTree<T>* getNextChild() const { return static_cast<PSUTree<T>*>(PSULink<T>::mNext); }
	PSUTree<T>* getPrevChild() const { return static_cast<PSUTree<T>*>(PSULink<T>::mPrev); } // Fabricated
	PSUTree<T>* getEndChild() const { return nullptr; }

	T* getObject() const { return static_cast<T*>(PSULink<T>::mObject); }
	PSUTree<T>* getParent() const { return static_cast<PSUTree<T>*>(PSULink<T>::mList); }
	u32 getNumChildren() const { return PSUList<T>::getNumLinks(); } // Fabricated

	bool appendChild(PSUTree<T>* child) { return PSUList<T>::append(child); }
	bool removeChild(PSUTree<T>* child) { return PSUList<T>::remove(child); }

	// Fabricated (based on context and Wind Waker's `JSUTree`)
	bool prependChild(PSUTree<T>* child) { return PSUList<T>::prepend(child); }
	bool insertChild(PSUTree<T>* before, PSULink<T>* child) { return PSUList<T>::insert(before, child); }

	// PSUList at _00
	// PSULink at _0C
};

/**
 * @brief Ancestor of JSupport's `JSUTreeIterator`
 */
template <typename T>
class PSUTreeIterator {
public:
	PSUTreeIterator()
	    : mTree(nullptr)
	{
	}
	PSUTreeIterator(PSUTree<T>* tree)
	    : mTree(tree)
	{
	}

	// these are all the inlines according to the DLL:
	bool operator==(const PSUTree<T>* other) const { return mTree == other; }; // Fabricated
	bool operator!=(const PSUTree<T>* other) const { return mTree != other; };

	PSUTreeIterator<T>& operator=(PSUTree<T>* tree)
	{
		mTree = tree;
		return *this;
	}

	PSUTreeIterator<T> operator++(int)
	{
		PSUTreeIterator<T> prev = *this;
		mTree                   = mTree->getNextChild();
		return prev;
	}

	PSUTreeIterator<T>& operator++()
	{
		mTree = mTree->getNextChild();
		return *this;
	}

	T* operator*() const { return mTree->getObject(); } // Fabricated
	T* operator->() const { return mTree->getObject(); }
	T* getObject() const { return mTree->getObject(); }

private:
	PSUTree<T>* mTree; // _00
};

#endif
