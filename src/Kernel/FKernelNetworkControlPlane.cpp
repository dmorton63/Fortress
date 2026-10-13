#include "Fortress/Kernel/FKernelNetworkControlPlane.hpp"

#include "Fortress/Kernel/FKernelNetworkTelemetry.hpp"

namespace Fortress::Kernel {

namespace {

static constexpr Fortress::Core::uint32 GMaxInterfaces = 8u;

static bool GInitialized = false;
static FKernelNetworkInterfaceSnapshot GInterfaces[GMaxInterfaces] = {};
static FKernelNetworkControlStats GStats = {};

static Fortress::Core::int32 FindInterfaceIndex(Fortress::Core::uint32 interfaceId) {
    for (Fortress::Core::uint32 i = 0u; i < GMaxInterfaces; i++) {
        if (GInterfaces[i].InUse && GInterfaces[i].InterfaceId == interfaceId) {
            return static_cast<Fortress::Core::int32>(i);
        }
    }

    return -1;
}

static Fortress::Core::int32 FindFreeInterfaceIndex() {
    for (Fortress::Core::uint32 i = 0u; i < GMaxInterfaces; i++) {
        if (!GInterfaces[i].InUse) {
            return static_cast<Fortress::Core::int32>(i);
        }
    }

    return -1;
}

static void RefreshNetworkTelemetry() {
    FKernelNetworkTelemetry::SetInterfaceCount(GStats.RegisteredInterfaceCount);
    FKernelNetworkTelemetry::SetLinkState(GStats.LinkUpInterfaceCount > 0u);
}

} // namespace

bool FKernelNetworkControlPlane::Initialize() {
    GInitialized = true;
    GStats = FKernelNetworkControlStats{};
    for (Fortress::Core::uint32 i = 0u; i < GMaxInterfaces; i++) {
        GInterfaces[i] = FKernelNetworkInterfaceSnapshot{};
    }

    RefreshNetworkTelemetry();
    return true;
}

bool FKernelNetworkControlPlane::RegisterInterface(Fortress::Core::uint32 interfaceId, const char *name, bool linkUp) {
    if (!GInitialized || interfaceId == 0u || name == nullptr || name[0] == '\0') {
        return false;
    }

    if (FindInterfaceIndex(interfaceId) >= 0) {
        return false;
    }

    const Fortress::Core::int32 freeIndex = FindFreeInterfaceIndex();
    if (freeIndex < 0) {
        return false;
    }

    GInterfaces[freeIndex] = FKernelNetworkInterfaceSnapshot{
        .InUse = true,
        .InterfaceId = interfaceId,
        .Name = name,
        .LinkUp = linkUp,
    };

    GStats.RegisteredInterfaceCount++;
    if (GStats.PrimaryInterfaceId == 0u) {
        GStats.PrimaryInterfaceId = interfaceId;
    }
    if (linkUp) {
        GStats.LinkUpInterfaceCount++;
    }

    RefreshNetworkTelemetry();
    return true;
}

bool FKernelNetworkControlPlane::SetInterfaceLinkState(Fortress::Core::uint32 interfaceId, bool linkUp) {
    if (!GInitialized) {
        GStats.FailedLinkStateChangeCount++;
        return false;
    }

    const Fortress::Core::int32 index = FindInterfaceIndex(interfaceId);
    if (index < 0) {
        GStats.FailedLinkStateChangeCount++;
        return false;
    }

    FKernelNetworkInterfaceSnapshot &iface = GInterfaces[index];
    if (iface.LinkUp == linkUp) {
        return true;
    }

    if (iface.LinkUp) {
        if (GStats.LinkUpInterfaceCount > 0u) {
            GStats.LinkUpInterfaceCount--;
        }
    } else {
        GStats.LinkUpInterfaceCount++;
    }

    iface.LinkUp = linkUp;
    RefreshNetworkTelemetry();
    return true;
}

bool FKernelNetworkControlPlane::GetInterface(Fortress::Core::uint32 interfaceId,
                                              FKernelNetworkInterfaceSnapshot &outInterface) {
    outInterface = FKernelNetworkInterfaceSnapshot{};
    if (!GInitialized) {
        return false;
    }

    const Fortress::Core::int32 index = FindInterfaceIndex(interfaceId);
    if (index < 0) {
        return false;
    }

    outInterface = GInterfaces[index];
    return true;
}

bool FKernelNetworkControlPlane::GetPrimaryInterfaceId(Fortress::Core::uint32 &outInterfaceId) {
    outInterfaceId = 0u;
    if (!GInitialized || GStats.PrimaryInterfaceId == 0u) {
        return false;
    }

    outInterfaceId = GStats.PrimaryInterfaceId;
    return true;
}

bool FKernelNetworkControlPlane::RecordRx(Fortress::Core::uint32 interfaceId, Fortress::Core::uint64 packetCount) {
    if (!GInitialized || packetCount == 0u) {
        GStats.FailedPacketRecordCount++;
        return false;
    }

    const Fortress::Core::int32 index = FindInterfaceIndex(interfaceId);
    if (index < 0) {
        GStats.FailedPacketRecordCount++;
        return false;
    }

    GInterfaces[index].RxPackets += packetCount;
    GStats.RxPackets += packetCount;
    FKernelNetworkTelemetry::RecordRx(packetCount);
    return true;
}

bool FKernelNetworkControlPlane::RecordTx(Fortress::Core::uint32 interfaceId, Fortress::Core::uint64 packetCount) {
    if (!GInitialized || packetCount == 0u) {
        GStats.FailedPacketRecordCount++;
        return false;
    }

    const Fortress::Core::int32 index = FindInterfaceIndex(interfaceId);
    if (index < 0) {
        GStats.FailedPacketRecordCount++;
        return false;
    }

    GInterfaces[index].TxPackets += packetCount;
    GStats.TxPackets += packetCount;
    FKernelNetworkTelemetry::RecordTx(packetCount);
    return true;
}

bool FKernelNetworkControlPlane::RecordDrop(Fortress::Core::uint32 interfaceId, Fortress::Core::uint64 packetCount) {
    if (!GInitialized || packetCount == 0u) {
        GStats.FailedPacketRecordCount++;
        return false;
    }

    const Fortress::Core::int32 index = FindInterfaceIndex(interfaceId);
    if (index < 0) {
        GStats.FailedPacketRecordCount++;
        return false;
    }

    GInterfaces[index].DropPackets += packetCount;
    GStats.DropPackets += packetCount;
    FKernelNetworkTelemetry::RecordDrop(packetCount);
    return true;
}

void FKernelNetworkControlPlane::GetStats(FKernelNetworkControlStats &outStats) {
    outStats = GStats;
}

void FKernelNetworkControlPlane::GetInterfaces(FKernelNetworkInterfaceSnapshot *outInterfaces,
                                               Fortress::Core::uint32 capacity,
                                               Fortress::Core::uint32 &outCount) {
    outCount = 0u;
    if (!GInitialized || outInterfaces == nullptr || capacity == 0u) {
        return;
    }

    for (Fortress::Core::uint32 i = 0u; i < GMaxInterfaces && outCount < capacity; i++) {
        if (!GInterfaces[i].InUse) {
            continue;
        }

        outInterfaces[outCount++] = GInterfaces[i];
    }
}

} // namespace Fortress::Kernel
