#ifndef FORTRESS_KERNEL_FKERNELHANDLETABLE_HPP
#define FORTRESS_KERNEL_FKERNELHANDLETABLE_HPP

#include "Fortress/Core/FTypes.hpp"

namespace Fortress::Kernel {

struct FKernelHandleSnapshot {
    bool InUse = false;
    Fortress::Core::uint32 HandleId = 0;
    Fortress::Core::uint16 HandleType = 0;
    Fortress::Core::uint64 Value = 0;
};

struct FKernelHandleTableStats {
    Fortress::Core::uint32 ActiveHandleCount = 0;
    Fortress::Core::uint32 LastAllocatedHandleId = 0;
    Fortress::Core::uint64 AllocateCount = 0;
    Fortress::Core::uint64 ReleaseCount = 0;
    Fortress::Core::uint64 QueryCount = 0;
    Fortress::Core::uint64 FailedAllocateCount = 0;
    Fortress::Core::uint64 FailedReleaseCount = 0;
    Fortress::Core::uint64 FailedQueryCount = 0;
};

class FKernelHandleTable {
  public:
    static bool Initialize();
    static bool Allocate(Fortress::Core::uint16 handleType,
                         Fortress::Core::uint64 value,
                         Fortress::Core::uint32 &outHandleId);
    static bool Release(Fortress::Core::uint32 handleId);
    static bool Query(Fortress::Core::uint32 handleId,
                      Fortress::Core::uint16 &outHandleType,
                      Fortress::Core::uint64 &outValue);
    static Fortress::Core::uint32 Clear();
    static void List(FKernelHandleSnapshot *outHandles,
             Fortress::Core::uint32 capacity,
             Fortress::Core::uint32 &outCount);
    static void GetStats(FKernelHandleTableStats &outStats);
};

} // namespace Fortress::Kernel

#endif
