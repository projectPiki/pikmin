#include "PSU/LinkList.h"

/**
 * @todo: Documentation
 */
PSUPtrLink::PSUPtrLink(void* object)
{
	mList   = nullptr;
	mObject = object;
	mPrev   = nullptr;
	mNext   = nullptr;
}

/**
 * @todo: Documentation
 */
PSUPtrLink::~PSUPtrLink()
{
	if (mList) {
		mList->remove(this);
	}
}

/**
 * @todo: Documentation
 * @note UNUSED Size: 00003C (Matching by size)
 */
PSUPtrList::PSUPtrList(bool initialize)
{
	if (initialize) {
		initiate();
	}
}

/**
 * @todo: Documentation
 */
PSUPtrList::~PSUPtrList()
{
	PSUPtrLink* link = mHead;
	for (int i = 0; i < mLinkCount; i++) {
		link->mList = nullptr;
		link        = link->mNext;
	}
}

/**
 * @todo: Documentation
 */
void PSUPtrList::initiate()
{
	mHead      = nullptr;
	mTail      = nullptr;
	mLinkCount = 0;
}

/**
 * @todo: Documentation
 * @note UNUSED Size: 000024
 */
void PSUPtrList::setFirst(PSUPtrLink* link)
{
	link->mList = this;
	link->mPrev = nullptr;
	link->mNext = nullptr;
	mHead = mTail = link;
	mLinkCount    = 1;
}

/**
 * @todo: Documentation
 */
bool PSUPtrList::append(PSUPtrLink* link)
{
	bool canAppend = (link->mList == nullptr);
	if (!canAppend) {
		canAppend = link->mList->remove(link);
	}

	if (canAppend) {
		if (mLinkCount == 0) {
			setFirst(link);
		} else {
			link->mList  = this;
			link->mPrev  = mTail;
			link->mNext  = nullptr;
			mTail->mNext = link;
			mTail        = link;
			mLinkCount++;
		}
	}

	return canAppend;
}

/**
 * @todo: Documentation
 * @note UNUSED Size: 0000BC (Matching by size)
 */
bool PSUPtrList::prepend(PSUPtrLink* link)
{
	bool canPrepend = (link->mList == nullptr);
	if (!canPrepend) {
		canPrepend = link->mList->remove(link);
	}

	if (canPrepend) {
		if (mLinkCount == 0) {
			setFirst(link);
		} else {
			link->mList  = this;
			link->mPrev  = nullptr;
			link->mNext  = mHead;
			mHead->mPrev = link;
			mHead        = link;
			mLinkCount++;
		}
	}

	return canPrepend;
}

/**
 * @todo: Documentation
 * @note UNUSED Size: 0001DC (Matching by size)
 */
bool PSUPtrList::insert(PSUPtrLink* list, PSUPtrLink* link)
{
	if (list == mHead) {
		return prepend(link);
	}
	if (list == nullptr) {
		return append(link);
	}
	if (list->mList != this) {
		return false;
	}

	bool canInsert = (link->mList == nullptr);
	if (!canInsert) {
		canInsert = link->mList->remove(link);
	}

	if (canInsert) {
		// Totally unnecessary variable... necessary for matching.
		PSUPtrLink* listPrev = list->mPrev;

		link->mList     = this;
		link->mPrev     = listPrev;
		link->mNext     = list;
		listPrev->mNext = link;
		list->mPrev     = link;
		mLinkCount++;
	}

	return canInsert;
}

/**
 * @todo: Documentation
 */
bool PSUPtrList::remove(PSUPtrLink* link)
{
	bool canRemove = (link->mList == this);
	if (canRemove) {
		if (mLinkCount == 1) {
			mHead = nullptr;
			mTail = nullptr;
		} else if (link == mHead) {
			link->mNext->mPrev = nullptr;
			mHead              = link->mNext;

		} else if (link == mTail) {
			link->mPrev->mNext = nullptr;
			mTail              = link->mPrev;

		} else {
			link->mPrev->mNext = link->mNext;
			link->mNext->mPrev = link->mPrev;
		}

		link->mList = nullptr;
		mLinkCount--;
	}

	return canRemove;
}

/**
 * @todo: Documentation
 * @note UNUSED Size: 000088 (Matching by size)
 */
PSUPtrLink* PSUPtrList::getNthLink(u32 n) const
{
	if (n >= mLinkCount) {
		return nullptr;
	}
	PSUPtrLink* link = mHead;
	for (u32 i = 0; i < n; ++i) {
		link = link->mNext;
	}
	return link;
}
