#ifndef FORTRESS_KERNEL_FKERNELNETWORKCONTROLPLANE_HPP
#define FORTRESS_KERNEL_FKERNELNETWORKCONTROLPLANE_HPP

#include "Fortress/Core/FTypes.hpp"

namespace Fortress::Kernel {

struct FKernelNetworkInterfaceSnapshot {
    bool InUse = false;
    Fortress::Core::uint32 InterfaceId = 0;
    const char *Name = nullptr;
    bool LinkUp = false;
    Fortress::Core::uint64 RxPackets = 0;
    Fortress::Core::uint64 TxPackets = 0;
    Fortress::Core::uint64 DropPackets = 0;
};

struct FKernelNetworkControlStats {
    Fortress::Core::uint32 RegisteredInterfaceCount = 0;
    Fortress::Core::uint32 LinkUpInterfaceCount = 0;
  Fortress::Core::uint32 PrimaryInterfaceId = 0;
    Fortress::Core::uint64 RxPackets = 0;
    Fortress::Core::uint64 TxPackets = 0;
    Fortress::Core::uint64 DropPackets = 0;
  Fortress::Core::uint64 FailedLinkStateChangeCount = 0;
  Fortress::Core::uint64 FailedPacketRecordCount = 0;
};

class FKernelNetworkControlPlane {
  public:
    static bool Initialize();
    static bool RegisterInterface(Fortress::Core::uint32 interfaceId, const char *name, bool linkUp);
    static bool SetInterfaceLinkState(Fortress::Core::uint32 interfaceId, bool linkUp);
    static bool GetInterface(Fortress::Core::uint32 interfaceId, FKernelNetworkInterfaceSnapshot &outInterface);
    static bool GetPrimaryInterfaceId(Fortress::Core::uint32 &outInterfaceId);
    static bool RecordRx(Fortress::Core::uint32 interfaceId, Fortress::Core::uint64 packetCount);
    static bool RecordTx(Fortress::Core::uint32 interfaceId, Fortress::Core::uint64 packetCount);
    static bool RecordDrop(Fortress::Core::uint32 interfaceId, Fortress::Core::uint64 packetCount);
    static void GetStats(FKernelNetworkControlStats &outStats);
    static void GetInterfaces(FKernelNetworkInterfaceSnapshot *outInterfaces,
                              Fortress::Core::uint32 capacity,
                              Fortress::Core::uint32 &outCount);
};

} // namespace Fortress::Kernel

#endif
