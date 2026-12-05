#pragma once

#include "Helper.h"
#include "WeaponDetection.h"
#include "NPCProtection.h"
#include "AILogging.h"

namespace MountedNPCCombatVR
{
	// ============================================
	// Configuration
	// ============================================
	
	extern float g_updateInterval;
	extern const int MAX_TRACKED_NPCS;
	extern const float FLEE_SAFE_DISTANCE;
	
	// ============================================
	// Player Mounted Combat State
	// ============================================
	
	extern bool g_playerInMountedCombat;
	extern bool g_playerTriggeredMountedCombat;
	extern bool g_playerWasMountedWhenCombatStarted;
	extern bool g_playerInExterior;
	extern bool g_playerIsDead;
	
	void UpdatePlayerMountedCombatState();
	bool IsPlayerMounted();
	bool IsPlayerInCombat();
	bool IsPlayerInExteriorCell();
	bool IsPlayerDead();
	void OnPlayerTriggeredMountedCombat(Actor* mountedNPC);

	// ============================================
	// Combat Class Types
	// ============================================
	
	enum class MountedCombatClass
	{
		None,
		GuardMelee,
		SoldierMelee,
		BanditRanged,
		MageCaster,
		CivilianFlee,
		Other           // Unknown/unclassified faction - defaults to aggressive melee behavior
	};
	
	// ============================================
	// Combat Class Global Bools
	// ============================================
	
	extern bool g_guardInMountedCombat;
	extern bool g_soldierInMountedCombat;
	extern bool g_banditInMountedCombat;
	extern bool g_mageInMountedCombat;
	extern bool g_civilianFleeing;

	// ============================================
	// Behavior Types
	// ============================================
	
	enum class MountedBehaviorType
	{
		Unknown,
		Aggressive,
		Passive
	};

	// ============================================
	// Combat State
	// ============================================
	
	enum class MountedCombatState
	{
		None,
		Engaging,
		Attacking,
		Circling,
		Charging,
		RangedAttack,
		Fleeing,
		Retreating
	};
	
	// ============================================
	// Mounted NPC Data
	// ============================================
	
	struct MountedNPCData
	{
		UInt32 actorFormID;
		UInt32 mountFormID;
		UInt32 targetFormID;
		MountedCombatState state;
		MountedBehaviorType behavior;
		MountedCombatClass combatClass;
		MountedWeaponInfo weaponInfo;
		float stateStartTime;
		float lastUpdateTime;
		float combatStartTime;
		float outOfCombatSince;  // When IsInCombat() first went false (0 = in combat)
		bool weaponDrawn;
		bool isValid;

		MountedNPCData() :
			actorFormID(0), mountFormID(0), targetFormID(0),
			state(MountedCombatState::None), behavior(MountedBehaviorType::Unknown),
			combatClass(MountedCombatClass::None), weaponInfo(),
			stateStartTime(0.0f), lastUpdateTime(0.0f), combatStartTime(0.0f),
			outOfCombatSince(0.0f), weaponDrawn(false), isValid(false)
		{}
		
		void Reset()
		{
			actorFormID = 0; mountFormID = 0; targetFormID = 0;
			state = MountedCombatState::None;
			behavior = MountedBehaviorType::Unknown;
			combatClass = MountedCombatClass::None;
			weaponInfo = MountedWeaponInfo();
			stateStartTime = 0.0f; lastUpdateTime = 0.0f; combatStartTime = 0.0f;
			outOfCombatSince = 0.0f;
			weaponDrawn = false; isValid = false;
		}
	};

	// ============================================
	// Core Functions
	// ============================================
	
	void InitMountedCombatSystem();
	void ShutdownMountedCombatSystem();
	void ResetAllMountedNPCs();
	void OnDismountBlocked(Actor* actor, Actor* mount);
	void UpdateMountedCombat();
	void UpdateCombatClassBools();

	// ============================================
	// NPC Tracking
	// ============================================
	
	MountedNPCData* GetOrCreateNPCData(Actor* actor);
	MountedNPCData* GetNPCData(UInt32 formID);
	MountedNPCData* GetNPCDataByIndex(int index);  // For iteration
	void RemoveNPCFromTracking(UInt32 formID);
	bool IsNPCTracked(UInt32 formID);
	int GetTrackedNPCCount();

	// ============================================
	// Faction / Behavior (defined in FactionData.cpp)
	// ============================================
	
	MountedBehaviorType DetermineBehaviorType(Actor* actor);
	MountedCombatClass DetermineCombatClass(Actor* actor);
	const char* GetCombatClassName(MountedCombatClass combatClass);
	bool IsGuardFaction(Actor* actor);
	bool IsSoldierFaction(Actor* actor);
	bool IsBanditFaction(Actor* actor);
	bool IsMageFaction(Actor* actor);
	bool IsCivilianFaction(Actor* actor);

	// ============================================
	// Combat Behavior
	// ============================================
	
	MountedCombatState DetermineAggressiveState(Actor* actor, Actor* mount, Actor* target, MountedWeaponInfo* weaponInfo);
	void ExecuteAggressiveBehavior(MountedNPCData* npcData, Actor* actor, Actor* mount, Actor* target);
	void ExecuteAttacking(Actor* actor, Actor* mount, Actor* target, MountedWeaponInfo* weaponInfo);
	void ExecuteCircling(Actor* actor, Actor* mount, Actor* target);

	// ============================================
	// Flee Behavior
	// ============================================
	
	MountedCombatState DeterminePassiveState(Actor* actor, Actor* mount, Actor* threat);
	void ExecutePassiveBehavior(MountedNPCData* npcData, Actor* actor, Actor* mount, Actor* threat);
	void ExecuteFleeing(Actor* actor, Actor* mount, Actor* threat);

	// ============================================
	// HOSTILE TARGET DETECTION & ENGAGEMENT
	// ============================================
	// Guards and soldiers will automatically engage
	// hostile NPCs within detection range (1400 units)
	// ============================================
	
	// Find the nearest hostile NPC within range of a mounted guard/soldier
	Actor* FindNearestHostileTarget(Actor* rider, float maxRange);
	
	// Force a mounted NPC into combat with a target
	// Sets combat target, draws weapon, injects follow package
	bool EngageHostileTarget(Actor* rider, Actor* target);
	
	// Scan all tracked mounted NPCs for nearby hostile targets
	// Called periodically from UpdateMountedCombat
	void ScanForHostileTargets();
	
	// Alert nearby mounted allies when a guard/soldier is attacked
	// This makes nearby guards join the fight against the attacker
	void AlertNearbyMountedAllies(Actor* attackedNPC, Actor* attacker);
	
	// ============================================
	// REMOUNT AI SCANNING
	// ============================================
	// Scans for dismounted NPCs in combat within 2000 units of player
	// and registers them with RemountAI for potential remount.
	// Applies to ANY humanoid NPC in combat - they don't need to have
	// been previously mounted. Called from UpdateMountedCombat.
	// ============================================
	
	void ScanForDismountedNPCsInCombat();

	// ============================================
	// External System Connections
	// ============================================
	
	Actor* GetCombatTarget(Actor* actor);
	float GetDistanceBetween(Actor* a, Actor* b);
	bool CanAttackTarget(Actor* actor, Actor* target, MountedWeaponInfo* weaponInfo);
	bool IsPathClear(Actor* mount, Actor* target);
	float GetCurrentGameTime();
	NiPoint3 GetFleeDirection(Actor* actor, Actor* threat);
	
	// ============================================
	// Disengage Cooldown System
	// ============================================
	// Prevents NPCs from immediately re-engaging after distance disengage
	// When an NPC disengages due to distance (> MaxCombatDistance), they
	// are put on a cooldown to prevent immediate re-triggering of combat.
	// ============================================
	
	// Check if an NPC is on disengage cooldown
	bool IsNPCOnDisengageCooldown(UInt32 npcFormID);
	
	// Add an NPC to the disengage cooldown list
	void AddNPCToDisengageCooldown(UInt32 npcFormID);
	
	// Clear all disengage cooldowns (called on system reset)
	void ClearAllDisengageCooldowns();

	// True if the NPC disengaged within the last 30 seconds (re-engage hysteresis)
	bool WasNPCRecentlyDisengaged(UInt32 npcFormID);

	// ============================================
	// Flying / Unreachable Targets and Horse Release
	// ============================================

	// True if the target is a dragon race or is more than FlyingTargetHeight above the rider.
	// Such targets are fought from horseback with ranged attacks; the horse holds position.
	bool IsTargetFlyingOrUnreachable(Actor* rider, Actor* target);

	// The game's current combat target for an actor (no tracking data, no locks), or nullptr
	Actor* GetGameCombatTarget(Actor* actor);

	// True if the actor has a bow, a staff or any spells
	bool HasRangedOption(Actor* actor);

	// True if the target is close enough to fight. reEngage = true applies the tighter
	// re-engage limit (hysteresis) used after a recent disengage.
	bool IsTargetWithinEngageRange(Actor* rider, Actor* target, bool reEngage);

	// Clear follow offset, combat target and aggression from a horse so it does not
	// chase anything after its rider is gone. evaluatePackages re-evaluates its AI.
	void ReleaseHorse(UInt32 mountFormID, bool evaluatePackages);

	// ============================================
	// Horse Animation & Combat Time Functions
	// (Previously in SingleMountedCombat)
	// ============================================
	
	// Initialization
	void InitSingleMountedCombat();
	void NotifyCombatStarted();
	float GetCombatElapsedTime();  // Returns seconds since combat started
	
	// Reset cached forms on game load (prevents stale pointers)
	void ResetSingleMountedCombatCache();
	
	// Animation Event Helper
	// Send an animation event to an actor's animation graph
	// Returns true if the event was accepted
	bool SendHorseAnimationEvent(Actor* actor, const char* eventName);
	
	// Horse Sprint Control
	// Start/stop horse sprint animation
	// StartHorseSprint includes cooldown check - won't spam if already sprinting
	void StartHorseSprint(Actor* horse);
	void StopHorseSprint(Actor* horse);
	
	// Check if horse is currently sprinting
	bool IsHorseSprinting(Actor* horse);
	
	// Horse Rear Up Animation
	// Play the rear up animation on a horse (no checks, just plays)
	// Returns true if animation was triggered successfully
	bool PlayHorseRearUpAnimation(Actor* horse);
}
