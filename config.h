#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <skse64/NiProperties.h>
#include <skse64/NiNodes.h>

#include "skse64\GameSettings.h"
#include "Utility.hpp"

#include <skse64/GameData.h>

#include "higgsinterface001.h"
#include "SkyrimVRESLAPI.h"

namespace MountedNPCCombatVR {

	const UInt32 MOD_VERSION = 0x10000;
	const std::string MOD_VERSION_STR = "1.0.0";
	extern int leftHandedMode;

	extern int logging;
	
	// ============================================
	// GENERAL SETTINGS
	// ============================================
	
	// NPC Dismount Prevention setting
	// When enabled, NPCs will not be forced to dismount when attacked
	extern bool PreventNPCDismountOnAttack;
	
	// Enable Remounting - allows dismounted NPCs to remount their horses
	extern bool EnableRemounting;
	
	// ============================================
	// COMBAT RANGE SETTINGS
	// ============================================
	
	// Weapon switch distance - distance at which rider switches between melee and bow
	extern float WeaponSwitchDistance;

	// Weapon switch distance for mounted NPC vs mounted NPC combat (non-player)
	extern float WeaponSwitchDistanceMounted;

	// Melee Range (On Foot) - how close the rider gets to an on-foot target (player)
	extern float MeleeRangeOnFoot;
	
	// Melee Range (On Foot NPC) - how close the rider gets to an on-foot NPC target (not player)
	// Needs to be larger because both are moving toward each other
	extern float MeleeRangeOnFootNPC;
	
	// Melee Range (Mounted) - how close the rider gets to a mounted target
	extern float MeleeRangeMounted;
	
	// ============================================
	// WEAPON SWITCH SETTINGS
	// ============================================
	
	// Weapon Switch Cooldown - seconds between weapon switches (prevents spam)
	extern float WeaponSwitchCooldown;
	
	// Sheathe Transition Time - seconds to wait for sheathe animation before equipping new weapon
	extern float SheatheTransitionTime;

	// Weapon Switch Hysteresis - a rider holding a melee weapon only switches back to the bow
	// once the target is at least (switch distance + this value) away. Prevents melee/bow
	// flapping when a target hovers around the switch distance.
	extern float WeaponSwitchHysteresis;

	// Minimum Weapon Hold Time - seconds a rider keeps a weapon after a switch before another
	// switch is allowed. Survives target changes and disengage/re-engage cycles.
	// Forced switches (bow at melee range) use the smaller of this and 1 second.
	extern float MinWeaponHoldTime;

	// Combat Exit Grace Period - seconds an actor must stay out of combat before the mod
	// stops all weapon management for it and drops it from weapon/combat tracking.
	// Covers brief IsInCombat() drops between targets. Followers are never drawn,
	// sheathed, equipped or unequipped by the mod while out of combat.
	extern float CombatExitGracePeriod;

	// ============================================
	// MOUNT ROTATION SETTINGS
	// ============================================
	
	// Horse Rotation Speed - how fast the horse rotates to face target (0.0-1.0)
	// Lower = slower/smoother rotation, Higher = faster/snappier rotation
	// Default: 0.15
	extern float HorseRotationSpeed;
	
	// ============================================
	// MELEE ATTACK ANGLE SETTINGS
	// ============================================
	
	// Attack Angle Threshold vs Player (radians) - how aligned the horse must be to attack
	// Default: 0.52 (~30 degrees) - increased for better close-range combat
	extern float AttackAnglePlayer;
	
	// Attack Angle Threshold vs NPC (radians) - more lenient for NPC targets
	// Default: 0.52 (~30 degrees) - easier to land hits on NPCs
	extern float AttackAngleNPC;
	
	// Attack Angle Threshold vs Mounted (radians) - for mounted vs mounted combat
	// Default: 0.35 (~20 degrees)
	extern float AttackAngleMounted;
	
	// Close Range Attack Distance - when target is closer than this, skip angle check entirely
	// This guarantees attacks will trigger when very close to the target
	// Default: 120.0 units
	extern float CloseRangeAttackDistance;
	
	// ============================================
	// CLOSE RANGE MELEE ASSAULT SETTINGS
	// ============================================
	
	// Distance threshold for triggering close range melee assault
	// When target is within this distance of rider's SIDE, rapid attacks begin
	// Default: 145.0 units
	extern float CloseRangeMeleeAssaultDistance;
	
	// Attack interval during close range melee assault (seconds)
	// Default: 1.0 second between attacks
	extern float CloseRangeMeleeAssaultInterval;
	
	// Distance threshold for locking horse rotation (ON FOOT TARGETS ONLY)
	// When target is closer than this, horse stops rotating to prevent spinning
	// Default: 140.0 units
	extern float CloseRangeRotationLockDistance;

	// ============================================
	// CHARGE MANEUVER SETTINGS
	// ============================================
	
	// Enable charge maneuver
	extern bool ChargeEnabled;
	
	// Chance (percent) to trigger charge when conditions are met
	extern int ChargeChancePercent;
	
	// Cooldown (seconds) between charge attempts
	extern float ChargeCooldown;
	
	// Minimum distance to trigger charge
	extern float ChargeMinDistance;
	
	// Maximum distance for charge
	extern float ChargeMaxDistance;
	
	// ============================================
	// RAPID FIRE MANEUVER SETTINGS
	// ============================================
	
	// Enable rapid fire maneuver
	extern bool RapidFireEnabled;
	
	// Chance (percent) to trigger rapid fire when conditions are met
	extern int RapidFireChancePercent;
	
	// Cooldown (seconds) between rapid fire attempts
	extern float RapidFireCooldown;
	
	// Duration (seconds) the horse stays stationary during rapid fire
	extern float RapidFireDuration;
	
	// Number of arrows fired during rapid fire
	extern int RapidFireShotCount;
	
	// ============================================
	// BOW ATTACK SETTINGS
	// ============================================
	
	// Enable ranged attacks
	extern bool RangedAttacksEnabled;
	
	// Minimum bow draw time (seconds)
	extern float BowDrawMinTime;
	
	// Maximum bow draw time (seconds)
	extern float BowDrawMaxTime;
	
	// ============================================
	// ARROW AIM SETTINGS
	// ============================================
	
	// Height offset for shooter position when firing arrows
	extern float ArrowShooterHeightOffset;
	
	// Target height offset when target is on foot (chest level)
	extern float ArrowTargetFootHeight;
	
	// Target height offset when target is mounted (chest level on horse)
	extern float ArrowTargetMountedHeight;
	
	// ============================================
	// REAR UP SETTINGS
	// ============================================
	
	// Enable rear up on approach
	extern bool RearUpEnabled;
	
	// Chance (percent) to rear up when approaching target
	extern int RearUpApproachChance;
	
	// Chance (percent) to rear up when taking damage
	extern int RearUpDamageChance;
	
	// Cooldown (seconds) between rear ups for the same horse
	extern float RearUpCooldown;
	
	// ============================================
	// STAND GROUND SETTINGS
	// ============================================
	
	// Enable stand ground maneuver
	extern bool StandGroundEnabled;
	
	// Must be within this distance to trigger
	extern float StandGroundMaxDistance;     	
	
	// Minimum stand time
	extern float StandGroundMinDuration;	
	
	// Maximum stand time
	extern float StandGroundMaxDuration;	
	
	// Chance to trigger per check
	extern int StandGroundChancePercent;	
	
	// How often to check
	extern float StandGroundCheckInterval;	
	
	// Cooldown between attempts
	extern float StandGroundCooldown;		

	// ============================================
	// SPECIAL RIDER COMBAT SETTINGS (Captains & Companions)
	// ============================================
	
	// ARCHER/RANGED combat role distance settings (bows)
	extern float RangedRoleMinDistance;    // If closer than this, switch to melee
	extern float RangedRoleIdealDistance;// Ideal distance to hold position
	extern float RangedRoleMaxDistanceMin;    // Minimum value for randomized max distance
	extern float RangedRoleMaxDistanceMax;    // Maximum value for randomized max distance
	extern float RangedPositionTolerance;// How close to ideal is "close enough"
	
	// Ranged fire distance settings
	extern float RangedFireMinDistance;       // Minimum distance to fire bow
	extern float RangedFireMaxDistance;       // Maximum distance to fire bow

	// ============================================
	// MAGE COMBAT DISTANCE SETTINGS
	// ============================================
	// Mages stay closer than archers since staff/magic has different effective range
	// Mages NEVER switch to melee - they stand ground if target gets too close
	
	extern float MageRoleMinDistance;         // If closer than this, mage stands ground
	extern float MageRoleIdealDistance;       // Ideal distance for mages to hold position
	extern float MageRoleMaxDistanceMin;// Minimum value for randomized max distance
	extern float MageRoleMaxDistanceMax;    // Maximum value for randomized max distance

	// ============================================
	// DYNAMIC RANGED ROLE SETTINGS (3+ Riders)
	// ============================================
	// When 3+ riders are in battle, one is assigned to ranged role
	// Leaders/Captains get priority, otherwise furthest rider from target
	// Ranged role maintains distance and uses bow, switches to melee if target closes in
	
	extern float DynamicRangedRoleIdealDistance;    // Distance ranged role tries to maintain (default 800)
	extern float DynamicRangedRoleMeleeThreshold;   // Below this, switch to melee mode (default 350)
	extern float DynamicRangedRoleReturnThreshold;  // Above this, return to ranged mode (default 500)
	extern float DynamicRangedRoleModeSwitchCooldown; // Cooldown between mode switches (default 3.0)
	extern int DynamicRangedRoleMinRiders;  // Minimum riders for ranged role assignment (default 3)

	// Role checking interval
	extern float RoleCheckInterval;       // Time in seconds to re-check roles

	// ============================================
	// HOSTILE DETECTION SETTINGS
	// ============================================
	
	// Range to detect hostile actors
	extern float HostileDetectionRange;
	
	// How often to scan for hostiles (seconds)
	extern float HostileScanInterval;
	
	// ============================================
	// TRACKING LIMITS
	// ============================================
	
	// Maximum number of mounted NPCs to track simultaneously
	// Range: 1-10 (hardcoded max is 10 for memory safety)
	extern int MaxTrackedMountedNPCs;
	
	// ============================================
	// COMPANION COMBAT SETTINGS
	// ============================================
	
	// Enable mounted companion combat
	// When enabled, player followers/teammates on horseback will 
	// automatically engage hostiles attacking the player
	extern bool CompanionCombatEnabled;
	
	// Maximum number of mounted companions to track
	// Range: 1-5 (hardcoded max is 5)
	extern int MaxTrackedCompanions;
	
	// Range to scan for mounted companions around player (game units)
	extern float CompanionScanRange;
	
	// How often to scan for new mounted companions (seconds)
	extern float CompanionScanInterval;
	
	// Range at which companions will detect hostile targets (game units)
	extern float CompanionTargetRange;
	
	// Range at which companions will engage a detected hostile (game units)
	extern float CompanionEngageRange;
	
	// How often to update companion combat behavior (seconds)
	extern float CompanionUpdateInterval;
	
	// Melee range for companions - how close they get to targets for melee attacks
	extern float CompanionMeleeRange;
	
	// ============================================
	// COMPANION NAME LIST (for mod-added followers)
	// ============================================
	
	// Maximum number of companion names that can be configured
	const int MAX_COMPANION_NAMES = 20;
	
	// Array of companion names to always treat as teammates
	// These are matched by name (case-insensitive partial match)
	extern std::string CompanionNameList[MAX_COMPANION_NAMES];
	extern int CompanionNameCount;
	
	// Check if an actor's name matches any in the companion list
	bool IsInCompanionNameList(const char* actorName);

	void loadConfig();
	
	void Log(const int msgLogLevel, const char* fmt, ...);
	enum eLogLevels
	{
		LOGLEVEL_ERR = 0,
		LOGLEVEL_WARN,
		LOGLEVEL_INFO,
	};


#define LOG(fmt, ...) Log(LOGLEVEL_WARN, fmt, ##__VA_ARGS__)
#define LOG_ERR(fmt, ...) Log(LOGLEVEL_ERR, fmt, ##__VA_ARGS__)
#define LOG_INFO(fmt, ...) Log(LOGLEVEL_INFO, fmt, ##__VA_ARGS__)


	
	// ============================================
	// MOUNTED ATTACK STAGGER SETTINGS
	// ============================================
	
	extern bool MountedAttackStaggerEnabled;      // Enable stagger on unblocked hits vs NPCs
	extern int MountedAttackStaggerChance;        // Chance to stagger (0-100)
	extern float MountedAttackStaggerForce;    // Knockback force
	
	// ============================================
	// MOUNTED ATTACK DAMAGE MULTIPLIER SETTINGS
	// ============================================
	
	// Damage multiplier for hostile riders (guards, soldiers, bandits) vs NPCs
	extern float HostileRiderDamageMultiplier;
	
	// Damage multiplier for companion riders vs NPCs
	extern float CompanionRiderDamageMultiplier;
	
	// ============================================
	// MOUNTED WEAPON REACH SETTINGS
	// ============================================
	
	// Additional reach bonus for two-handed weapons (greatswords, battleaxes)
	// Makes 2H weapons more effective for mounted combat
	extern float TwoHandedReachBonus;

	// ============================================
	// COMBAT DISTANCE SETTINGS
	// ============================================
	
	// Maximum distance before NPC disengages from combat
	extern float MaxCombatDistance;
	
	// Maximum distance for companions before disengaging (can be larger)
	extern float MaxCompanionCombatDistance;
	
	// Distance within which NPCs will re-engage with player after losing combat state
	// Only applies to hostile NPCs
	extern float ReEngageDistance;

	// Seconds after a distance disengage before the NPC can be re-tracked by the mod
	// (the NPC stays mounted during this time; it just isn't driven by the mod)
	extern float DisengageCooldown;

	// ============================================
	// FLYING / UNREACHABLE TARGET SETTINGS
	// ============================================

	// A target this many units above the rider (or of a dragon race) is treated as
	// flying/unreachable: the rider stays mounted, holds position and uses the bow.
	extern float FlyingTargetHeight;

	// Maximum 3D distance at which riders keep fighting a flying target with ranged attacks
	extern float MaxRangedEngageDistance;

	// Seconds a flying target must stay beyond MaxRangedEngageDistance before the rider disengages
	extern float UnreachableDisengageDelay;

	// ============================================
	// MAGE SPELL CASTING SETTINGS
	// ============================================
	
	// Spell Origin Offsets - where the spell appears to originate from
	// These make spells appear to come from the staff/hand position
	extern float SpellOriginForwardOffset;  // Forward toward target (staff tip reach)
	extern float SpellOriginRightOffset;    // Slightly right (staff held in right hand)
	extern float SpellOriginUpOffset;       // Up to staff height (mounted rider)
	
	// Spell Casting Timing
	extern float SpellChargeMinTime;        // Minimum charge time before casting (seconds)
	extern float SpellChargeMaxTime;      // Maximum charge time before casting (seconds)
	extern float SpellCooldownTime;         // Cooldown after cast before next spell (seconds)
	
	// Spell Range Settings
	extern float SpellRangeMin;             // Minimum distance to cast spells
	extern float SpellRangeMax;             // Maximum distance to cast spells (2000)
	
	// Spell Target Height Offsets
	extern float SpellTargetFootHeight;     // Target height offset when on foot
	extern float SpellTargetMountedHeight;  // Target height offset when mounted
}