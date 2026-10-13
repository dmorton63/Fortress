#include "Fortress/Kernel/FKernelHandleTable.hpp"

namespace Fortress::Kernel {

namespace {

static constexpr Fortress::Core::uint32 GMaxHandleSlots = 128u;

struct FKernelHandleSlot {
    bool InUse = false;
    Fortress::Core::uint16 HandleType = 0;
    Fortress::Core::uint64 Value = 0;
};

static bool GInitialized = false;
static FKernelHandleSlot GSlots[GMaxHandleSlots] = {};
static FKernelHandleTableStats GStats = {};

} // namespace

bool FKernelHandleTable::Initialize() {
    GInitialized = true;
    GStats = FKernelHandleTableStats{};
    for (Fortress::Core::uint32 i = 0u; i < GMaxHandleSlots; i++) {
        GSlots[i] = FKernelHandleSlot{};
    }

    return true;
}

bool FKernelHandleTable::Allocate(Fortress::Core::uint16 handleType,
                                  Fortress::Core::uint64 value,
                                  Fortress::Core::uint32 &outHandleId) {
    outHandleId = 0u;
    if (!GInitialized || handleType == 0u) {
        GStats.FailedAllocateCount++;
        return false;
    }

    for (Fortress::Core::uint32 i = 0u; i < GMaxHandleSlots; i++) {
        if (GSlots[i].InUse) {
            continue;
        }

        GSlots[i] = FKernelHandleSlot{
            .InUse = true,
            .HandleType = handleType,
            .Value = value,
        };
        GStats.ActiveHandleCount++;
        GStats.AllocateCount++;
        outHandleId = i + 1u;
        GStats.LastAllocatedHandleId = outHandleId;
        return true;
    }

    GStats.FailedAllocateCount++;
    return false;
}

bool FKernelHandleTable::Release(Fortress::Core::uint32 handleId) {
    if (!GInitialized || handleId == 0u || handleId > GMaxHandleSlots) {
        GStats.FailedReleaseCount++;
        return false;
    }

    FKernelHandleSlot &slot = GSlots[handleId - 1u];
    if (!slot.InUse) {
        GStats.FailedReleaseCount++;
        return false;
    }

    slot = FKernelHandleSlot{};
    if (GStats.ActiveHandleCount > 0u) {
        GStats.ActiveHandleCount--;
    }
    GStats.ReleaseCount++;
    return true;
}

bool FKernelHandleTable::Query(Fortress::Core::uint32 handleId,
                               Fortress::Core::uint16 &outHandleType,
                               Fortress::Core::uint64 &outValue) {
    outHandleType = 0u;
    outValue = 0u;
    GStats.QueryCount++;
    if (!GInitialized || handleId == 0u || handleId > GMaxHandleSlots) {
        GStats.FailedQueryCount++;
        return false;
    }

    const FKernelHandleSlot &slot = GSlots[handleId - 1u];
    if (!slot.InUse) {
        GStats.FailedQueryCount++;
        return false;
    }

    outHandleType = slot.HandleType;
    outValue = slot.Value;
    return true;
}

Fortress::Core::uint32 FKernelHandleTable::Clear() {
    if (!GInitialized) {
        return 0u;
    }

    Fortress::Core::uint32 clearedCount = 0u;
    for (Fortress::Core::uint32 i = 0u; i < GMaxHandleSlots; i++) {
        if (!GSlots[i].InUse) {
            continue;
        }

        GSlots[i] = FKernelHandleSlot{};
        clearedCount++;
    }

    GStats.ActiveHandleCount = 0u;
    return clearedCount;
}

void FKernelHandleTable::List(FKernelHandleSnapshot *outHandles,
                              Fortress::Core::uint32 capacity,
                              Fortress::Core::uint32 &outCount) {
    outCount = 0u;
    if (!GInitialized || outHandles == nullptr || capacity == 0u) {
        return;
    }

    for (Fortress::Core::uint32 i = 0u; i < GMaxHandleSlots && outCount < capacity; i++) {
        if (!GSlots[i].InUse) {
            continue;
        }

        outHandles[outCount++] = FKernelHandleSnapshot{
            .InUse = true,
            .HandleId = i + 1u,
            .HandleType = GSlots[i].HandleType,
            .Value = GSlots[i].Value,
        };
    }
}

void FKernelHandleTable::GetStats(FKernelHandleTableStats &outStats) {
    outStats = GStats;
}

} // namespace Fortress::Kernel
