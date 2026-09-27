#ifndef _NAVISTATE_H
#define _NAVISTATE_H

#include "Navi.h"
#include "StateMachine.h"
#include "Vector.h"
#include "Win.h"
#include "types.h"

class NaviState;

/**
 * @brief TODO
 */
enum NaviStateID {
	NAVISTATE_NULL        = -1,
	NAVISTATE_Walk        = 0,
	NAVISTATE_Throw       = 1,
	NAVISTATE_ThrowWait   = 2,
	NAVISTATE_Gather      = 3,
	NAVISTATE_Release     = 4,
	NAVISTATE_Nuku        = 5,
	NAVISTATE_NukuAdjust  = 6,
	NAVISTATE_Pressed     = 7,
	NAVISTATE_Flick       = 8,
	NAVISTATE_Funbari     = 9,
	NAVISTATE_Rope        = 10,
	NAVISTATE_RopeExit    = 11,
	NAVISTATE_Container   = 12,
	NAVISTATE_Ufo         = 13,
	NAVISTATE_UfoAccess   = 14,
	NAVISTATE_PartsAccess = 15,
	NAVISTATE_Pick        = 16,
	NAVISTATE_Idle        = 17,
	NAVISTATE_Stuck       = 18,
	NAVISTATE_Bury        = 19,
	NAVISTATE_Geyzer      = 20, // dev spelling
	NAVISTATE_DemoWait    = 21,
	NAVISTATE_DemoInf     = 22,
	NAVISTATE_Starting    = 23,
	NAVISTATE_Pellet      = 24,
	NAVISTATE_DemoSunset  = 25,
	NAVISTATE_Sow         = 26,
	NAVISTATE_Water       = 27,
	NAVISTATE_Attack      = 28,
	NAVISTATE_Dead        = 29,
	NAVISTATE_Push        = 30,
	NAVISTATE_PushPiki    = 31,
	NAVISTATE_Lock        = 32,
	NAVISTATE_PikiZero    = 33,
	NAVISTATE_Clear       = 34,
	NAVISTATE_IroIro      = 35,
	NAVISTATE_Count, // 36
};

/**
 * @brief TODO
 */
class NaviState : public AState<Navi> {
public:
	inline NaviState(int stateID)
	    : AState<Navi>(stateID)
	{
	}

	virtual bool invincible(Navi*) { return false; } // _50 (weak)

	// _00     = VTBL
	// _00-_10 = AState
};

/**
 * @brief TODO
 */
class NaviStateMachine : public StateMachine<Navi> {
public:
	virtual void init(Navi*); // _08

	NaviState* getNaviState(Navi*);

	// _00     = VTBL
	// _00-_1C = StateMachine
	// TODO: members
};

/**
 * @brief TODO
 *
 * @note Size: 0x1C.
 */
class NaviAttackState : public NaviState {
public:
	NaviAttackState();

	virtual void procAnimMsg(Navi*, MsgAnim*); // _20
	virtual void init(Navi*);                  // _38
	virtual void exec(Navi*);                  // _3C
	virtual void cleanup(Navi*);               // _40
	virtual void resume(Navi*);                // _44
	virtual void restart(Navi*);               // _48

	// _00     = VTBL
	// _00-_10 = NaviState
	u16 mAttackPhase;      // _10
	bool mGatherRequested; // _12
	f32 _14;               // _14
	f32 _18;               // _18
};

/**
 * @brief TODO
 *
 * @note Size: 0x20.
 */
class NaviBuryState : public NaviState {
public:
	NaviBuryState();

	virtual void procAnimMsg(Navi*, MsgAnim*);      // _20
	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual bool invincible(Navi*) { return true; } // _50

	// _00     = VTBL
	// _00-_10 = NaviState
	Vector3f mPreviousStickInput; // _10
	u8 mBuryState;                // _1C
	u8 mEscapeAttemptCounter;     // _1D
	u8 mValidEscapeAttempts;      // _1E
	u8 mEscapeTimer;              // _1F
};

/**
 * @brief TODO
 *
 * @note Size: 0x10.
 */
class NaviClearState : public NaviState {
public:
	NaviClearState();

	virtual void procAnimMsg(Navi*, MsgAnim*); // _20
	virtual void init(Navi*);                  // _38
	virtual void exec(Navi*);                  // _3C
	virtual void cleanup(Navi*);               // _40

	// _00     = VTBL
	// _00-_10 = NaviState
};

/**
 * @brief TODO
 *
 * @note Size: 0x30.
 */
class NaviContainerState : public NaviState, virtual public ContainerWin::Listener, virtual public GmWin::CloseListener {
public:
	NaviContainerState();

	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual bool invincible(Navi*) { return true; } // _50
	virtual void informWin(int signedPikiCount);    // _54
	virtual void onCloseWindow();                   // _58

	void enterPikis(Navi*, int);
	void exitPikis(Navi*, int);

	// _00     = VTBL
	// _00-_10 = NaviState
	// _10     = ContainerWin::Listener ptr
	// _14     = GmWin::CloseListener ptr
	int mContainerWinEvent; // _18
	int mContainerWinCount; // _1C
	                        // ContainerWin::Listener
	                        // GmWin::CloseListener
};

/**
 * @brief TODO
 *
 * @note Size: 0x10.
 */
class NaviDeadState : public NaviState {
public:
	NaviDeadState();

	virtual void procAnimMsg(Navi*, MsgAnim*);      // _20
	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual void restart(Navi*);                    // _48
	virtual bool invincible(Navi*) { return true; } // _50

	// _00     = VTBL
	// _00-_10 = NaviState
};

/**
 * @brief TODO
 *
 * @note Size: 0x10.
 */
class NaviDemoInfState : public NaviState {
public:
	NaviDemoInfState();

	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual bool invincible(Navi*) { return true; } // _50

	// _00     = VTBL
	// _00-_10 = NaviState
};

/**
 * @brief TODO
 *
 * @note Size: 0x40.
 */
class NaviDemoSunsetState : public NaviState {
public:
	NaviDemoSunsetState();

	/**
	 * @brief TODO
	 */
	enum DemoStateID {
		DEMOSTATE_Go      = 0,
		DEMOSTATE_Look    = 1,
		DEMOSTATE_Whistle = 2,
		DEMOSTATE_Wait    = 3,
		DEMOSTATE_Sit     = 4,
		DEMOSTATE_Count, // 5
	};

	/**
	 * @brief TODO
	 */
	struct DemoStateMachine : public StateMachine<NaviDemoSunsetState> {
		virtual void init(NaviDemoSunsetState*); // _08

		// _00     = VTBL
		// _00-_1C = StateMachine
		// TODO: members
	};

	/**
	 * @brief TODO
	 */
	struct DemoState : public AState<NaviDemoSunsetState> {
		inline DemoState(int stateID)
		    : AState<NaviDemoSunsetState>(stateID)
		{
		}

		// _00     = VTBL
		// _00-_10 = AState
	};

	/**
	 * @brief TODO
	 */
	struct GoState : public DemoState {
		inline GoState()
		    : DemoState(DEMOSTATE_Go)
		{
		}

		virtual void procAnimMsg(NaviDemoSunsetState*, MsgAnim*); // _20
		virtual void init(NaviDemoSunsetState*);                  // _38
		virtual void exec(NaviDemoSunsetState*);                  // _3C
		virtual void cleanup(NaviDemoSunsetState*);               // _40

		// _00     = VTBL
		// _00-_0C = AState
		int mStumbleLoopCount; // _10
		bool mIsStumbling;     // _14
	};

	/**
	 * @brief TODO
	 */
	struct LookState : public DemoState {
		inline LookState()
		    : DemoState(DEMOSTATE_Look)
		{
		}

		virtual void procAnimMsg(NaviDemoSunsetState*, MsgAnim*); // _20
		virtual void init(NaviDemoSunsetState*);                  // _38
		virtual void exec(NaviDemoSunsetState*);                  // _3C
		virtual void cleanup(NaviDemoSunsetState*);               // _40

		// _00     = VTBL
		// _00-_0C = AState
		// TODO: members
	};

	/**
	 * @brief TODO
	 */
	struct SitState : public DemoState {
		inline SitState()
		    : DemoState(DEMOSTATE_Sit)
		{
		}

		virtual void init(NaviDemoSunsetState*);    // _38
		virtual void exec(NaviDemoSunsetState*);    // _3C
		virtual void cleanup(NaviDemoSunsetState*); // _40

		// _00     = VTBL
		// _00-_0C = AState
		// TODO: members
	};

	/**
	 * @brief TODO
	 */
	struct WaitState : public DemoState {
		inline WaitState()
		    : DemoState(DEMOSTATE_Wait)
		{
		}

		virtual void init(NaviDemoSunsetState*);    // _38
		virtual void exec(NaviDemoSunsetState*);    // _3C
		virtual void cleanup(NaviDemoSunsetState*); // _40

		// _00     = VTBL
		// _00-_0C = AState
		// TODO: members
	};

	/**
	 * @brief TODO
	 */
	struct WhistleState : public DemoState {
		inline WhistleState()
		    : DemoState(DEMOSTATE_Whistle)
		{
		}

		virtual void procAnimMsg(NaviDemoSunsetState*, MsgAnim*); // _20
		virtual void init(NaviDemoSunsetState*);                  // _38
		virtual void exec(NaviDemoSunsetState*);                  // _3C
		virtual void cleanup(NaviDemoSunsetState*);               // _40

		void enterAllPikis(NaviDemoSunsetState*);

		// _00     = VTBL
		// _00-_0C = AState
		int mWhistleLoopCount; // _10
	};

	virtual void procAnimMsg(Navi*, MsgAnim*); // _20
	virtual void init(Navi*);                  // _38
	virtual void exec(Navi*);                  // _3C
	virtual void cleanup(Navi*);               // _40

	void setActors(Navi*);

	AState<NaviDemoSunsetState>* getCurrState() { return mCurrentState; }

	void setCurrState(AState<NaviDemoSunsetState>* state) { mCurrentState = state; }

	// _00     = VTBL
	// _00-_10 = NaviState
	Navi* mNavi;                                // _10
	Vector3f mStartPos;                         // _14
	Vector3f mGoalPos;                          // _20
	f32 mGoalDistance;                          // _2C
	f32 mSunsetTimer;                           // _30
	bool mOpenedAccount;                        // _34
	DemoStateMachine* mStateMachine;            // _38
	AState<NaviDemoSunsetState>* mCurrentState; // _3C, unknown
};

/**
 * @brief TODO
 *
 * @note Size: 0x1C.
 */
class NaviDemoWaitState : public NaviState {
public:
	NaviDemoWaitState();

	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual bool invincible(Navi*) { return true; } // _50

	// _00     = VTBL
	// _00-_10 = NaviState
	Vector3f mLookAtPos; // _10
};

/**
 * @brief TODO
 *
 * @note Size: 0x24.
 */
class NaviFlickState : public NaviState {
public:
	NaviFlickState();

	virtual void procAnimMsg(Navi*, MsgAnim*);      // _20
	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual bool invincible(Navi*) { return true; } // _50

	// _00     = VTBL
	// _00-_10 = NaviState
	u16 mFlickState;          // _10
	f32 mGetupAnimationTimer; // _14
	f32 mDirection;           // _18
	f32 mRandVariation;       // _1C
	f32 mIntensity;           // _20
};

/**
 * @brief TODO
 *
 * @note Size: 0x10.
 */
class NaviFunbariState : public NaviState {
public:
	NaviFunbariState();

	virtual void procAnimMsg(Navi*, MsgAnim*); // _20
	virtual void init(Navi*);                  // _38
	virtual void exec(Navi*);                  // _3C
	virtual void cleanup(Navi*);               // _40

	// _00     = VTBL
	// _00-_10 = NaviState
};

/**
 * @brief TODO
 *
 * @note Size: 0x1C.
 */
class NaviGatherState : public NaviState {
public:
	NaviGatherState();

	virtual void procAnimMsg(Navi*, MsgAnim*); // _20
	virtual void init(Navi*);                  // _38
	virtual void exec(Navi*);                  // _3C
	virtual void cleanup(Navi*);               // _40
	virtual void resume(Navi*);                // _44
	virtual void restart(Navi*);               // _48

	// _00     = VTBL
	// _00-_10 = NaviState
	u16 mWhistleAnimPhase;       // _10
	f32 mWhistleCallRadius;      // _14
	bool mWhistleEffectsStopped; // _18
};

/**
 * @brief TODO
 *
 * @note Size: 0x34.
 */
class NaviGeyzerState : public NaviState {
public:
	NaviGeyzerState();

	virtual void procBounceMsg(Navi*, MsgBounce*);  // _0C
	virtual void procAnimMsg(Navi*, MsgAnim*);      // _20
	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual bool invincible(Navi*) { return true; } // _50

	// _00     = VTBL
	// _00-_10 = NaviState
	u16 mGeyserState;               // _10
	f32 mGetupDelayTimer;           // _14
	f32 mPlayerDirection;           // _18
	f32 mSpinDelta;                 // _1C
	Vector3f mLaunchTargetPos;      // _20
	f32 mRiseTargetHeight;          // _2C
	bool mHasAppliedLaunchVelocity; // _30
};

/**
 * @brief TODO
 *
 * @note Size: 0x18.
 */
class NaviIdleState : public NaviState {
public:
	NaviIdleState();

	virtual void procAnimMsg(Navi*, MsgAnim*); // _20
	virtual void init(Navi*);                  // _38
	virtual void exec(Navi*);                  // _3C
	virtual void cleanup(Navi*);               // _40

	// _00     = VTBL
	// _00-_10 = NaviState
	u8 _10[0x4];         // _10, unknown
	bool mStopBeingIdle; // _14
};

/**
 * @brief TODO
 *
 * @note Size: 0x10.
 */
class NaviIroIroState : public NaviState {
public:
	NaviIroIroState();

	virtual void init(Navi*);    // _38
	virtual void exec(Navi*);    // _3C
	virtual void cleanup(Navi*); // _40

	// _00     = VTBL
	// _00-_10 = NaviState
};

/**
 * @brief TODO
 *
 * @note Size: 0x10.
 */
class NaviLockState : public NaviState {
public:
	NaviLockState();

	virtual void init(Navi*);    // _38
	virtual void exec(Navi*);    // _3C
	virtual void cleanup(Navi*); // _40

	// _00     = VTBL
	// _00-_10 = NaviState
};

/**
 * @brief TODO
 *
 * @note Size: 0x30.
 */
class NaviNukuAdjustState : public NaviState {
public:
	NaviNukuAdjustState();

	virtual void init(Navi*);    // _38
	virtual void exec(Navi*);    // _3C
	virtual void cleanup(Navi*); // _40
	virtual void resume(Navi*);  // _44
	virtual void restart(Navi*); // _48

	// _00     = VTBL
	// _00-_10 = NaviState
	f32 mTargetFaceDirection;   // _10
	Vector3f mApproachPosition; // _14
	bool _20;                   // _20
	Vector3f mLastPosition;     // _24
};

/**
 * @brief TODO
 *
 * @note Size: 0x18.
 */
class NaviNukuState : public NaviState {
public:
	NaviNukuState();

	virtual void procAnimMsg(Navi*, MsgAnim*);      // _20
	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual bool invincible(Navi*) { return true; } // _50

	// _00     = VTBL
	// _00-_10 = NaviState
	u16 mPullCountRemaining;  // _10
	bool _12;                 // _12
	bool mExtractKeyReleased; // _13
	bool mWantsNextPluck;     // _14
	bool _15;                 // _15
};

/**
 * @brief TODO
 *
 * @note Size: 0x14.
 */
class NaviPartsAccessState : public NaviState {
public:
	NaviPartsAccessState();

	virtual void procAnimMsg(Navi*, MsgAnim*);      // _20
	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual bool invincible(Navi*) { return true; } // _50

	// _00     = VTBL
	// _00-_10 = NaviState
	bool mHasShownPartText; // _10
};

/**
 * @brief TODO
 *
 * @note Size; 0x14.
 */
class NaviPelletState : public NaviState {
public:
	NaviPelletState();

	virtual void procAnimMsg(Navi*, MsgAnim*);      // _20
	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual bool invincible(Navi*) { return true; } // _50

	// _00     = VTBL
	// _00-_10 = NaviState
	bool mIsFinished; // _10
};

/**
 * @brief TODO
 *
 * @note Size: 0x10.
 */
class NaviPickState : public NaviState {
public:
	NaviPickState();

	virtual void procAnimMsg(Navi*, MsgAnim*); // _20
	virtual void init(Navi*);                  // _38
	virtual void exec(Navi*);                  // _3C
	virtual void cleanup(Navi*);               // _40

	// _00     = VTBL
	// _00-_10 = NaviState
};

/**
 * @brief TODO
 *
 * @note Size: 0x18.
 */
class NaviPikiZeroState : public NaviState {
public:
	NaviPikiZeroState();

	virtual void procAnimMsg(Navi*, MsgAnim*);      // _20
	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual bool invincible(Navi*) { return true; } // _50

	// _00     = VTBL
	// _00-_10 = NaviState
	bool _10;               // _10
	bool _11;               // _11
	u16 mGameOverCountdown; // _12
	u32 _14;                // _14
};

/**
 * @brief TODO
 *
 * @note Size: 0x10.
 */
class NaviPressedState : public NaviState {
public:
	NaviPressedState();

	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual bool invincible(Navi*) { return true; } // _50

	// _00     = VTBL
	// _00-_10 = NaviState
};

/**
 * @brief TODO
 *
 * @note Size: 0x14.
 */
class NaviPushPikiState : public NaviState {
public:
	NaviPushPikiState();

	virtual void procCollideMsg(Navi*, MsgCollide*); // _1C
	virtual void procAnimMsg(Navi*, MsgAnim*);       // _20
	virtual void init(Navi*);                        // _38
	virtual void exec(Navi*);                        // _3C
	virtual void cleanup(Navi*);                     // _40

	// _00     = VTBL
	// _00-_10 = NaviState
	int mHasPushContact; // _10
};

/**
 * @brief TODO
 *
 * @note Size: 0x14.
 */
class NaviPushState : public NaviState {
public:
	NaviPushState();

	virtual void procAnimMsg(Navi*, MsgAnim*);       // _20
	virtual void procOffWallMsg(Navi*, MsgOffWall*); // _2C
	virtual void init(Navi*);                        // _38
	virtual void exec(Navi*);                        // _3C
	virtual void cleanup(Navi*);                     // _40

	// _00     = VTBL
	// _00-_10 = NaviState
	bool mIsFinishing; // _10
};

/**
 * @brief TODO
 *
 * @note Size: 0x14.
 */
class NaviReleaseState : public NaviState {
public:
	NaviReleaseState();

	virtual void procAnimMsg(Navi*, MsgAnim*); // _20
	virtual void init(Navi*);                  // _38
	virtual void exec(Navi*);                  // _3C
	virtual void cleanup(Navi*);               // _40

	// _00     = VTBL
	// _00-_10 = NaviState
	bool mCanInterruptToGather; // _10
};

/**
 * @brief TODO
 *
 * @note Size: 0x10.
 */
class NaviRopeExitState : public NaviState {
public:
	NaviRopeExitState();

	virtual void procBounceMsg(Navi*, MsgBounce*); // _0C
	virtual void init(Navi*);                      // _38
	virtual void exec(Navi*);                      // _3C
	virtual void cleanup(Navi*);                   // _40

	// _00     = VTBL
	// _00-_10 = NaviState
};

/**
 * @brief TODO
 *
 * @note Size: 0x10.
 */
class NaviRopeState : public NaviState {
public:
	NaviRopeState();

	virtual void init(Navi*);    // _38
	virtual void exec(Navi*);    // _3C
	virtual void cleanup(Navi*); // _40

	// _00     = VTBL
	// _00-_10 = NaviState
};

/**
 * @brief TODO
 *
 * @note Size: 0x10.
 */
class NaviSowState : public NaviState {
public:
	NaviSowState();

	virtual void init(Navi*);    // _38
	virtual void exec(Navi*);    // _3C
	virtual void cleanup(Navi*); // _40

	// _00     = VTBL
	// _00-_10 = NaviState
};

/**
 * @brief TODO
 *
 * @note Size: 0x40.
 */
class NaviStartingState : public NaviState {
public:
	enum EStartPhase {
		STARTPHASE_Delay         = 0,
		STARTPHASE_MoveToGoal    = 1,
		STARTPHASE_PlayStartAnim = 2,
	};

	NaviStartingState();

	virtual void procCollideMsg(Navi*, MsgCollide*); // _1C
	virtual void procAnimMsg(Navi*, MsgAnim*);       // _20
	virtual void init(Navi*);                        // _38
	virtual void exec(Navi*);                        // _3C
	virtual void cleanup(Navi*);                     // _40

	// _00     = VTBL
	// _00-_10 = NaviState
	f32 mStartDelayTimer;      // _10
	Vector3f mWalkTargetPos;   // _14
	Vector3f mLookAtTargetPos; // _20
	u32 _2C;                   // _2C
	u16 mStartPhase;           // _30
	bool mIsStartAnimComplete; // _32
	Vector3f mLastPosition;    // _34
};

/**
 * @brief State when navi has puffmin stuck to it.
 *
 * @note Size: 0x24.
 */
class NaviStuckState : public NaviState {
public:
	NaviStuckState();

	virtual void init(Navi*);    // _38
	virtual void exec(Navi*);    // _3C
	virtual void cleanup(Navi*); // _40

	// _00     = VTBL
	// _00-_10 = NaviState
	Vector3f mPrevStickDir; // _10, last recorded main joystick direction
	f32 mIdleTimer;         // _1C, resets recorded action attempts when this hits 0
	int mActionCount;       // _20
};

/**
 * @brief TODO
 *
 * @note Size: 0x18.
 */
class NaviThrowState : public NaviState {
public:
	NaviThrowState();

	virtual void procTargetMsg(Navi*, MsgTarget*); // _18
	virtual void procAnimMsg(Navi*, MsgAnim*);     // _20
	virtual void init(Navi*);                      // _38
	virtual void exec(Navi*);                      // _3C
	virtual void cleanup(Navi*);                   // _40

	// _00     = VTBL
	// _00-_10 = NaviState
	bool mHasThrownPiki; // _10
	bool _11;            // _11
	Piki* mTargetPiki;   // _14
};

/**
 * @brief TODO
 *
 * @note Size: 0x2C.
 */
class NaviThrowWaitState : public NaviState {
public:
	NaviThrowWaitState();

	virtual void procAnimMsg(Navi*, MsgAnim*); // _20
	virtual void init(Navi*);                  // _38
	virtual void exec(Navi*);                  // _3C
	virtual void cleanup(Navi*);               // _40
	virtual void resume(Navi*);                // _44
	virtual void restart(Navi*);               // _48

	void sortPikis(Navi*);

	// unused/inlined:
	void lockHangPiki(Navi*);

	// _00     = VTBL
	// _00-_10 = NaviState
	Piki* mHeldThrowPiki;         // _10
	Piki* mPendingThrowPiki;      // _14
	int mThrowChargeLevel;        // _18
	bool mIsHoldingThrowPiki;     // _1C
	u32 _20;                      // _20
	f32 mPendingThrowPikiTimeout; // _24
	f32 mSortDelayTimer;          // _28
};

/**
 * @brief TODO
 *
 * @note Size: 0x14.
 */
class NaviUfoAccessState : public NaviState {
public:
	NaviUfoAccessState();

	virtual void procAnimMsg(Navi*, MsgAnim*);      // _20
	virtual void init(Navi*);                       // _38
	virtual void exec(Navi*);                       // _3C
	virtual void cleanup(Navi*);                    // _40
	virtual bool invincible(Navi*) { return true; } // _50

	// _00     = VTBL
	// _00-_10 = NaviState
	bool mHasShownUfoText; // _10
};

/**
 * @brief TODO
 *
 * @note Size: 0x24.
 */
class NaviUfoState : public NaviState {
public:
	NaviUfoState();

	virtual void procCollideMsg(Navi*, MsgCollide*); // _1C
	virtual void procAnimMsg(Navi*, MsgAnim*);       // _20
	virtual void init(Navi*);                        // _38
	virtual void exec(Navi*);                        // _3C
	virtual void cleanup(Navi*);                     // _40
	virtual bool invincible(Navi*) { return true; }  // _50

	// _00     = VTBL
	// _00-_10 = NaviState
	u16 mState;             // _10
	u16 mRecoveryTimer;     // _12
	Vector3f mLastPosition; // _14
	s8 mPunchCooldownTimer; // _20
	bool mHasReachedUfo;    // _21
};

/**
 * @brief TODO
 *
 * @note Size: 0x20.
 */
class NaviWalkState : public NaviState {
public:
	NaviWalkState();

	virtual void procCollideMsg(Navi*, MsgCollide*); // _1C
	virtual void procWallMsg(Navi*, MsgWall*);       // _28
	virtual void procOffWallMsg(Navi*, MsgOffWall*); // _2C
	virtual void init(Navi*);                        // _38
	virtual void exec(Navi*);                        // _3C
	virtual void cleanup(Navi*);                     // _40
	virtual void restart(Navi*);                     // _48

	// _00     = VTBL
	// _00-_10 = NaviState
	Creature* _10;       // _10, unknown
	f32 _14;             // _14
	int mIsTouchingWall; // _18
	f32 _1C;             // _1C
};

/**
 * @brief TODO
 *
 * @note Size: 0x10.
 */
class NaviWaterState : public NaviState {
public:
	NaviWaterState();

	virtual void init(Navi*);    // _38
	virtual void exec(Navi*);    // _3C
	virtual void cleanup(Navi*); // _40

	// _00     = VTBL
	// _00-_10 = NaviState
};

#endif
