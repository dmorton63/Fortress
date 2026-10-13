#include "Fortress/Kernel/FKernelCapabilityGate.hpp"

#include "Fortress/Kernel/FPortManager.hpp"

namespace Fortress::Kernel {

namespace {

static constexpr Fortress::Core::uint32 GMaxExplicitGrants = 32u;

struct FKernelCapabilityGrant {
    bool InUse = false;
    Fortress::Core::uint16 PortId = 0;
    Fortress::Core::uint32 ServiceId = 0;
};

static bool GInitialized = false;
static FKernelCapabilityGateStats GStats = {};
static FKernelCapabilityGrant GGrants[GMaxExplicitGrants] = {};

static Fortress::Core::int32 FindGrantIndex(Fortress::Core::uint16 portId, Fortress::Core::uint32 serviceId) {
    for (Fortress::Core::uint32 i = 0u; i < GMaxExplicitGrants; i++) {
        if (GGrants[i].InUse && GGrants[i].PortId == portId && GGrants[i].ServiceId == serviceId) {
            return static_cast<Fortress::Core::int32>(i);
        }
    }

    return -1;
}

static Fortress::Core::int32 FindFreeGrantIndex() {
    for (Fortress::Core::uint32 i = 0u; i < GMaxExplicitGrants; i++) {
        if (!GGrants[i].InUse) {
            return static_cast<Fortress::Core::int32>(i);
        }
    }

    return -1;
}

} // namespace

bool FKernelCapabilityGate::Initialize() {
    GInitialized = true;
    GStats = FKernelCapabilityGateStats{};
    for (Fortress::Core::uint32 i = 0u; i < GMaxExplicitGrants; i++) {
        GGrants[i] = FKernelCapabilityGrant{};
    }
    return true;
}

bool FKernelCapabilityGate::GrantServicePortCapability(Fortress::Core::uint16 portId,
                                                       Fortress::Core::uint32 serviceId) {
    if (!GInitialized || portId == 0u || serviceId == 0u) {
        GStats.FailedGrantCount++;
        return false;
    }

    if (FindGrantIndex(portId, serviceId) >= 0) {
        return true;
    }

    const Fortress::Core::int32 freeIndex = FindFreeGrantIndex();
    if (freeIndex < 0) {
        GStats.FailedGrantCount++;
        return false;
    }

    GGrants[freeIndex] = FKernelCapabilityGrant{
        .InUse = true,
        .PortId = portId,
        .ServiceId = serviceId,
    };
    GStats.GrantCount++;
    GStats.ActiveGrantCount++;
    return true;
}

bool FKernelCapabilityGate::RevokeServicePortCapability(Fortress::Core::uint16 portId,
                                                        Fortress::Core::uint32 serviceId) {
    if (!GInitialized || portId == 0u || serviceId == 0u) {
        GStats.FailedRevokeCount++;
        return false;
    }

    const Fortress::Core::int32 index = FindGrantIndex(portId, serviceId);
    if (index < 0) {
        GStats.FailedRevokeCount++;
        return false;
    }

    GGrants[index] = FKernelCapabilityGrant{};
    if (GStats.ActiveGrantCount > 0u) {
        GStats.ActiveGrantCount--;
    }
    GStats.RevokeCount++;
    return true;
}

Fortress::Core::uint32 FKernelCapabilityGate::ClearExplicitGrants() {
    if (!GInitialized) {
        return 0u;
    }

    Fortress::Core::uint32 clearedCount = 0u;
    for (Fortress::Core::uint32 i = 0u; i < GMaxExplicitGrants; i++) {
        if (!GGrants[i].InUse) {
            continue;
        }

        GGrants[i] = FKernelCapabilityGrant{};
        clearedCount++;
    }

    GStats.ActiveGrantCount = 0u;
    return clearedCount;
}

void FKernelCapabilityGate::GetExplicitGrants(FKernelCapabilityGrantSnapshot *outGrants,
                                              Fortress::Core::uint32 capacity,
                                              Fortress::Core::uint32 &outCount) {
    outCount = 0u;
    if (!GInitialized || outGrants == nullptr || capacity == 0u) {
        return;
    }

    for (Fortress::Core::uint32 i = 0u; i < GMaxExplicitGrants && outCount < capacity; i++) {
        if (!GGrants[i].InUse) {
            continue;
        }

        outGrants[outCount++] = FKernelCapabilityGrantSnapshot{
            .InUse = true,
            .PortId = GGrants[i].PortId,
            .ServiceId = GGrants[i].ServiceId,
        };
    }
}

bool FKernelCapabilityGate::CheckServicePortCapability(Fortress::Core::uint16 portId,
                                                       Fortress::Core::uint32 serviceId) {
    if (!GInitialized) {
        return false;
    }

    const bool explicitAllowed = (FindGrantIndex(portId, serviceId) >= 0);
    const bool policyAllowed = FPortManager::CanServiceAccessPort(portId, serviceId);
    const bool allowed = explicitAllowed || policyAllowed;
    GStats.CheckCount++;
    GStats.LastPortId = portId;
    GStats.LastServiceId = serviceId;
    GStats.LastAllowed = allowed;
    GStats.LastRuleMatched = explicitAllowed;
    if (!allowed) {
        GStats.DeniedCount++;
    }

    return allowed;
}

void FKernelCapabilityGate::GetStats(FKernelCapabilityGateStats &outStats) {
    outStats = GStats;
}

} // namespace Fortress::Kernel
