#include <reeot/reeot.hpp>

namespace {

namespace engine = reeot::engine;

using reeot::At;
using reeot::BigU32;
using reeot::operator""_class;

const reeot::Setting open_doors("open_doors");

// Doors of a whole chapter. The level behind them is not always there, and behind two there is none
struct LevelDoor {
  reeot::Text name;
  uint32_t level;  // 506 is 05A_SMA_060, 0 is a dead end
};
constexpr LevelDoor kLevelDoors[] = {{"ClosedDoor@11C_SMA_050_Corridors99_T", 0},
                                     {"DOR_InPortal_02@06B_SM99_040_PortalRoom99_T", 0},
                                     {"Door040To050@03_SMA_Main", 305},
                                     {"Door_Transition_050To060@05_SMA_Main", 506},
                                     {"DOR_Timed_ToTankRoom02@06_SM99_Main", 604},
                                     {"Door_030To040PortalRoomOut@06_SM99_Main", 610},
                                     {"DOR_OneWay_SamplingStation@12_SM99_Main", 1209},
                                     {"DOR_Key_ToPortalRoom@15_SMA_Main", 1506}};

// They stand in a doorway, and the door alone would not let him through
constexpr reeot::Text kBarriers[] = {
    "DOR_Barrier_Exit@02C_SM99_050_PortalRoom99",
    "ING_RobotLock@04A_SM99_010_RobotHangarA99",
    "ING_RobotLock@04A_SM99_030_HangarToElevator99_T",
    "PRP_Destructible_BarrierMissile@08B_SM99_030_MechanicalRoomA",
    "PRP_Destructible_BarrierMissile@08B_SM99_065_AlchemaxMainFrame_T",
    "ING_RobotLock_01@14B_SM99_040_AntiGravCenter99",
    "ING_RobotLock_02@14B_SM99_040_AntiGravCenter99",
    "ING_Destructible_BloquantdePorte_01@16A_SM99_020_GalleryA99",
    "ING_Destructible_BloquantdePorte_01@16A_SM99_030_GalleryB99",
    "ING__Destructible_BloquantdePorte_01@16A_SM99_042_Office99"};

bool MayOpen() {
  constexpr reeot::Function<uint32_t(uint32_t level)> kGetLevelState{0x881D9868};
  constexpr uint32_t kIsThere = 3;
  constexpr reeot::TableFunction<engine::Object(engine::Object, uint32_t)> kGetObject{
      engine::kObjectFunctions, 4};
  const engine::Object door = kGetObject(engine::kSelf, 0);
  for (const LevelDoor& other : kLevelDoors) {
    if (door == reeot::FindObject(other.name)) {
      return other.level != 0 && kGetLevelState(other.level) == kIsThere;
    }
  }
  return true;
}

// Runs for a door that is off or locked. The door then does what it does after the last key
REEOT_HOOK(UpdateShutDoor, 0x881908B0, void, (uint32_t door, float seconds)) {
  constexpr reeot::Function<bool(uint32_t door)> kIsHeroNear{0x88191DF8};
  constexpr uint32_t kLocked = 6;
  constexpr uint32_t kClosed = 2;
  constexpr uint32_t kNone = 8;
  constexpr uint32_t kHasMachine = 5;
  constexpr uint8_t kShowsTime = 0x10;
  constexpr uint32_t kSetMachine = 0xB6B38B8E;
  BigU32& asked = At<BigU32>(door, 0x138);
  if (open_doors.IsOn() && At<reeot::BigU16>(door, 0x14) == kLocked && asked == kNone &&
      kIsHeroNear(door) && MayOpen()) {
    asked = kClosed;
    At<uint8_t>(door, 0x14C) &= uint8_t(~kShowsTime);
    if (At<BigU32>(At<BigU32>(door, 4), 0x34) == kHasMachine) {
      uint8_t is_on = 0;
      engine::Send(kSetMachine, &is_on, At<BigU32>(door, 0xFC));
    }
  }
  original.Continue();
}

REEOT_ON(kReeotEventFrame) {
  constexpr float kNear = 6.5f;
  static uint32_t frame = 0;
  if (++frame % 8 != 0) {
    return;
  }
  const engine::Object played = engine::GetHero();
  if (!open_doors.IsOn() || !engine::IsThere(played)) {
    return;
  }
  for (const reeot::Text& name : kBarriers) {
    const engine::Object barrier = reeot::FindObject(name);
    if (barrier != engine::kNoObject && engine::IsActive(barrier) &&
        reeot::GetLength(engine::GetPosition(barrier) - engine::GetPosition(played)) < kNear) {
      reeot::SendAction(barrier, "NextDestructionStageAction"_class);
    }
  }
}

}  // namespace
