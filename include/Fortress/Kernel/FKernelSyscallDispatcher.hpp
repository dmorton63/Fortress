#ifndef FORTRESS_KERNEL_FKERNELSYSCALLDISPATCHER_HPP
#define FORTRESS_KERNEL_FKERNELSYSCALLDISPATCHER_HPP

#include "Fortress/Core/FTypes.hpp"

namespace Fortress::Kernel {

using FKernelSyscallHandler = Fortress::Core::uint64 (*)(Fortress::Core::uint64 arg0,
                                                         Fortress::Core::uint64 arg1,
                                                         Fortress::Core::uint64 arg2,
                                                         Fortress::Core::uint64 arg3,
                                                         void *context);

struct FKernelSyscallDispatcherStats {
    Fortress::Core::uint32 AbiVersion = 0;
    Fortress::Core::uint32 RegisteredHandlerCount = 0;
    Fortress::Core::uint32 LastSyscallId = 0;
    Fortress::Core::uint64 FailedRegisterCount = 0;
    Fortress::Core::uint64 DispatchCount = 0;
    Fortress::Core::uint64 InvalidDispatchCount = 0;
    Fortress::Core::uint64 LastResult = 0;
    bool LastDispatchOk = false;
};

class FKernelSyscallDispatcher {
  public:
    static bool Initialize(Fortress::Core::uint32 abiVersion);
    static bool RegisterHandler(Fortress::Core::uint32 syscallId, FKernelSyscallHandler handler, void *context);
    static void GetRegisteredHandlers(Fortress::Core::uint32 *outSyscallIds,
                      Fortress::Core::uint32 capacity,
                      Fortress::Core::uint32 &outCount);
    static bool Dispatch(Fortress::Core::uint32 syscallId,
                         Fortress::Core::uint64 arg0,
                         Fortress::Core::uint64 arg1,
                         Fortress::Core::uint64 arg2,
                         Fortress::Core::uint64 arg3,
                         Fortress::Core::uint64 &outResult);
    static void GetStats(FKernelSyscallDispatcherStats &outStats);
};

} // namespace Fortress::Kernel

#endif
