#ifndef FORTRESS_KERNEL_FKERNELCAPABILITYGATE_HPP
#define FORTRESS_KERNEL_FKERNELCAPABILITYGATE_HPP

#include "Fortress/Core/FTypes.hpp"

namespace Fortress::Kernel {

struct FKernelCapabilityGrantSnapshot {
    bool InUse = false;
    Fortress::Core::uint16 PortId = 0;
    Fortress::Core::uint32 ServiceId = 0;
};

struct FKernelCapabilityGateStats {
    Fortress::Core::uint64 CheckCount = 0;
    Fortress::Core::uint64 DeniedCount = 0;
    Fortress::Core::uint64 GrantCount = 0;
    Fortress::Core::uint64 RevokeCount = 0;
    Fortress::Core::uint64 FailedGrantCount = 0;
    Fortress::Core::uint64 FailedRevokeCount = 0;
    Fortress::Core::uint32 ActiveGrantCount = 0;
    Fortress::Core::uint16 LastPortId = 0;
    Fortress::Core::uint32 LastServiceId = 0;
    bool LastAllowed = false;
    bool LastRuleMatched = false;
};

class FKernelCapabilityGate {
  public:
    static bool Initialize();
    static bool GrantServicePortCapability(Fortress::Core::uint16 portId, Fortress::Core::uint32 serviceId);
    static bool RevokeServicePortCapability(Fortress::Core::uint16 portId, Fortress::Core::uint32 serviceId);
    static Fortress::Core::uint32 ClearExplicitGrants();
    static void GetExplicitGrants(FKernelCapabilityGrantSnapshot *outGrants,
                                  Fortress::Core::uint32 capacity,
                                  Fortress::Core::uint32 &outCount);
    static bool CheckServicePortCapability(Fortress::Core::uint16 portId, Fortress::Core::uint32 serviceId);
    static void GetStats(FKernelCapabilityGateStats &outStats);
};

} // namespace Fortress::Kernel

#endif
